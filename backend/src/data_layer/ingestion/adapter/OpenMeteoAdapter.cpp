#include "data_layer/ingestion/adapter/OpenMeteoAdapter.h"

#include <atomic>
#include <thread>
#include <nlohmann/json.hpp>

namespace data_layer
{
    domain::FetchResult OpenMeteoAdapter::fetch(const domain::Selection &selection)
    {
        storage_.clear();
        domain::FetchResult result;

        // Finds the City objects from their CityIds to access their coordinates
        std::vector<const domain::City *> cities;
        for (const domain::CityId &id : selection.cities)
        {
            if (const domain::City *city = domain::findCity(catalogue_, id))
            {
                cities.push_back(city);
            }
        }

        // Split requested metrics into weather (daily) and air quality (hourly) endpoints
        std::vector<const domain::Metric *> weatherMetrics;
        std::vector<const domain::Metric *> airMetrics;

        // Filter metrics that belong to Open-Meteo from the selection
        for (domain::MetricId id : selection.metrics)
        {
            if (const domain::Metric *metric = domain::findMetric(catalogue_, id))
            {
                if (metric->source == domain::Source::OpenMeteo)
                {
                    if (metric->sourceRef == "pm2_5")
                    {
                        airMetrics.push_back(metric);
                    }
                    else
                    {
                        weatherMetrics.push_back(metric);
                    }
                }
            }
        }

        // Restrict queries to 2023 - 2025 to stay within Open-Meteo's per minute quota and prevent HTTP 429 data loss
        // This preserves recent observations so the interpolation service can accurately extrapolate 2026 values
        std::vector<domain::Year> targetYears;

        for (domain::Year year : selection.years)
        {
            if (int(year) >= 2023 && int(year) <= 2025)
            {
                targetYears.push_back(year);
            }
        }

        if (cities.empty() || (weatherMetrics.empty() && airMetrics.empty()) || targetYears.empty())
        {
            return result;
        }

        // Cap the worker pool
        const int maxConcurrency = 8;
        const int totalTasks = int(cities.size());
        int workerCount = maxConcurrency;

        // If fewer cities are requested than the maxConcurrency
        if (totalTasks < maxConcurrency)
        {
            workerCount = totalTasks;
        }

        std::atomic<int> nextTask{0}; // Atomic counter so threads claim cities without contention
        std::mutex resultMutex;       // Mutex shared across worker threads to synchronize writes

        std::vector<std::thread> workers; // Spawn the worker threads
        workers.reserve(workerCount);

        // Each thread pulls (city, year) tasks until the queue is exhausted
        for (int w = 0; w < workerCount; w++)
        {
            workers.emplace_back([&]()
                                 {
            // Keep pulling tasks from the shared queue until no tasks remain
            while (true)
            {
                // Atomically fetch the current index and increment it for the next worker
                const int idx = nextTask.fetch_add(1);

                // Exit the loop once all tasks have been claimed
                if (idx >= totalTasks)
                {
                    break;
                }

                fetchCity(*cities[idx], targetYears, weatherMetrics, airMetrics, result, resultMutex);
            } });
        }

        // Block until all worker threads finish processing their assigned cities
        for (std::thread &worker : workers)
        {
            worker.join();
        }

        return result;
    }

    void OpenMeteoAdapter::fetchCity(
        const domain::City &city,
        const std::vector<domain::Year> &years,
        const std::vector<const domain::Metric *> &weatherMetrics,
        const std::vector<const domain::Metric *> &airMetrics,
        domain::FetchResult &result,
        std::mutex &resultMutex)
    {
        // Format full range start and end date for API queries (YYYY-01-01 to YYYY-12-31)
        int minYear = int(years[0]);
        int maxYear = int(years[0]);
        for (domain::Year y : years)
        {
            if (int(y) < minYear)
            {
                minYear = int(y);
            }

            if (int(y) > maxYear)
            {
                maxYear = int(y);
            }
        }
        const std::string startDate = std::to_string(minYear) + "-01-01";
        const std::string endDate = std::to_string(maxYear) + "-12-31";

        // Process daily weather metrics (temperature, precipitation, sunshine)
        if (!weatherMetrics.empty())
        {
            // Creation of the query parameters
            std::string dailyParams;
            for (int i = 0; i < weatherMetrics.size(); ++i)
            {
                dailyParams += weatherMetrics[i]->sourceRef;
                if (i + 1 < weatherMetrics.size())
                {
                    dailyParams += ",";
                }
            }

            // Create the archive API endpoint URL for the weatherMetrics vector
            std::string weatherUrl = "https://archive-api.open-meteo.com/v1/archive?latitude=" +
                                     std::to_string(city.latitude) +
                                     "&longitude=" + std::to_string(city.longitude) +
                                     "&start_date=" + startDate +
                                     "&end_date=" + endDate +
                                     "&daily=" + dailyParams +
                                     "&models=era5" +
                                     "&timezone=auto";

            // Execute GET HTTP request
            HttpResponse response = client_.get(weatherUrl);

            // Handle the HTTP failure by registering errors for all metrics and their year
            if (!response.error.empty() || response.status != 200)
            {
                domain::FailureReason reason;
                std::string detail;

                if (response.timedOut)
                {
                    reason = domain::FailureReason::Timeout;
                }
                else
                {
                    reason = domain::FailureReason::HttpError;
                }

                if (response.error.empty())
                {
                    detail = ("HTTP status " + std::to_string(response.status));
                }
                else
                {
                    detail = response.error;
                }

                // Lock the mutex while appending failures across worker threads
                std::lock_guard<std::mutex> lock(resultMutex);
                for (const domain::Metric *metric : weatherMetrics)
                {
                    for (domain::Year year : years)
                    {
                        result.failures.push_back({domain::Source::OpenMeteo, city.id, metric->id, year, reason, detail});
                    }
                }
            }
            else
            {
                try
                {
                    // Parse response body into a JSON structure
                    auto json = nlohmann::json::parse(response.body);
                    const auto &daily = json.at("daily"); // Access the 'daily' object holding the data for each metric
                    const auto &times = daily.at("time");

                    for (const domain::Metric *metric : weatherMetrics)
                    {
                        // Ensure the JSON contains the requested metric
                        if (!daily.contains(metric->sourceRef))
                        {
                            std::lock_guard<std::mutex> lock(resultMutex);
                            for (domain::Year year : years)
                            {
                                result.failures.push_back({domain::Source::OpenMeteo, city.id, metric->id, year, domain::FailureReason::ParseError, "Missing metric in the JSON"});
                            }
                            continue;
                        }

                        const auto &values = daily.at(metric->sourceRef);

                        // Lock the mutex while writing observations to storage_ and pointers to result
                        std::lock_guard<std::mutex> lock(resultMutex);

                        // Process each requested year separately
                        for (domain::Year year : years)
                        {
                            const std::string yearPrefix = std::to_string(int(year));
                            double sum = 0;
                            int validCount = 0;

                            // Loop to calculate sum and valid element count, skipping the null values
                            for (int i = 0; i < times.size() && i < values.size(); ++i)
                            {
                                if (!values[i].is_null() && times[i].get<std::string>().rfind(yearPrefix, 0) == 0) // Check if date starts with yearPrefix
                                {
                                    sum += values[i].get<double>();
                                    validCount++;
                                }
                            }

                            // Skip this year if no valid data was found
                            if (validCount == 0)
                            {
                                result.failures.push_back({domain::Source::OpenMeteo, city.id, metric->id, year, domain::FailureReason::ParseError, "Empty or an array with all null values"});
                                continue;
                            }

                            // Compute yearly final value according to each metric
                            double finalValue = 0;
                            
                            if (metric->sourceRef == "temperature_2m_mean")
                            {
                                // Calculate the annual average temperature (ºC)
                                finalValue = sum / validCount;
                            }
                            else if (metric->sourceRef == "precipitation_sum")
                            {
                                // Calculate the total annual precipitations (mm)
                                finalValue = sum;
                            }
                            else if (metric->sourceRef == "sunshine_duration")
                            {
                                // Convert the annual total of sunshine seconds into hours
                                finalValue = sum / 3600;
                            }

                            storage_.push_back({city.id, metric->id, year, finalValue});
                            result.observations.push_back(&storage_.back());
                        }
                    }
                }
                catch (const std::exception &error)
                {
                    // Lock the mutex before recording JSON parsing errors
                    std::lock_guard<std::mutex> lock(resultMutex);
                    for (const domain::Metric *metric : weatherMetrics)
                    {
                        for (domain::Year year : years)
                        {
                            result.failures.push_back({domain::Source::OpenMeteo, city.id, metric->id, year, domain::FailureReason::ParseError, error.what()});
                        }
                    }
                }
            }
        }

        // Process the hourly air quality metric (pm2_5)
        if (!airMetrics.empty())
        {
            // Creation of the query parameters
            std::string hourlyParams;
            for (int i = 0; i < airMetrics.size(); ++i)
            {
                hourlyParams += airMetrics[i]->sourceRef;
                if (i + 1 < airMetrics.size())
                {
                    hourlyParams += ",";
                }
            }

            std::string airUrl = "https://air-quality-api.open-meteo.com/v1/air-quality?latitude=" +
                                 std::to_string(city.latitude) +
                                 "&longitude=" + std::to_string(city.longitude) +
                                 "&start_date=" + startDate +
                                 "&end_date=" + endDate +
                                 "&hourly=" + hourlyParams;

            // Execute GET HTTP request
            HttpResponse response = client_.get(airUrl);

            // Handle the HTTP failure by registering errors for all metrics and their year
            if (!response.error.empty() || response.status != 200)
            {
                domain::FailureReason reason;
                std::string detail;

                if (response.timedOut)
                {
                    reason = domain::FailureReason::Timeout;
                }
                else
                {
                    reason = domain::FailureReason::HttpError;
                }

                if (response.error.empty())
                {
                    detail = ("HTTP status " + std::to_string(response.status));
                }
                else
                {
                    detail = response.error;
                }

                // Lock the mutex while appending failures across worker threads
                std::lock_guard<std::mutex> lock(resultMutex);
                for (const domain::Metric *metric : airMetrics)
                {
                    for (domain::Year year : years)
                    {
                        result.failures.push_back({domain::Source::OpenMeteo, city.id, metric->id, year, reason, detail});
                    }
                }
            }
            else
            {
                try
                {
                    // Parse response body into a JSON structure
                    auto json = nlohmann::json::parse(response.body);
                    const auto &hourly = json.at("hourly"); // Access the 'hourly' object holding the data for the metric
                    const auto &times = hourly.at("time");

                    for (const domain::Metric *metric : airMetrics)
                    {
                        // Ensure the JSON contains the requested metric
                        if (!hourly.contains(metric->sourceRef))
                        {
                            std::lock_guard<std::mutex> lock(resultMutex);
                            for (domain::Year year : years)
                            {
                                result.failures.push_back({domain::Source::OpenMeteo, city.id, metric->id, year, domain::FailureReason::ParseError, "Missing metric in the JSON"});
                            }
                            continue;
                        }

                        const auto &values = hourly.at(metric->sourceRef);

                        // Lock the mutex while writing observations to storage_ and pointers to result
                        std::lock_guard<std::mutex> lock(resultMutex);

                        // Process each requested year separately
                        for (domain::Year year : years)
                        {
                            const std::string yearPrefix = std::to_string(int(year));
                            double sum = 0;
                            int validCount = 0;

                            // Loop to calculate sum and valid element count, skipping the null values
                            for (int i = 0; i < times.size() && i < values.size(); ++i)
                            {
                                if (!values[i].is_null() && times[i].get<std::string>().rfind(yearPrefix, 0) == 0) // Check if date starts with yearPrefix
                                {
                                    sum += values[i].get<double>();
                                    validCount++;
                                }
                            }

                            // Skip this year if no valid data was found
                            if (validCount == 0)
                            {
                                result.failures.push_back({domain::Source::OpenMeteo, city.id, metric->id, year, domain::FailureReason::ParseError, "Empty or an array with all null values"});
                                continue;
                            }

                            // Calculate the annual average pm2_5 concentration
                            double finalValue = sum / validCount;

                            storage_.push_back({city.id, metric->id, year, finalValue});
                            result.observations.push_back(&storage_.back());
                        }
                    }
                }
                catch (const std::exception &error)
                {
                    // Lock the mutex before recording JSON parsing errors
                    std::lock_guard<std::mutex> lock(resultMutex);
                    for (const domain::Metric *metric : airMetrics)
                    {
                        for (domain::Year year : years)
                        {
                            result.failures.push_back({domain::Source::OpenMeteo, city.id, metric->id, year, domain::FailureReason::ParseError, error.what()});
                        }
                    }
                }
            }
        }
    }
}