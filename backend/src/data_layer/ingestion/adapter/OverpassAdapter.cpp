#include "data_layer/ingestion/adapter/OverpassAdapter.h"

#include <atomic>
#include <thread>
#include <nlohmann/json.hpp>

namespace data_layer
{

    namespace
    {
        const std::string kOverpassUrl = "https://overpass.openstreetmap.fr/api/interpreter";

        // Encodes the Overpass query because the HTTP requests require special characters to be accepted
        std::string encodeUrl(const std::string &input)
        {
            // Lookup table of the 256 ASCII byte values to convert non-accepted characters into hexadecimal strings (%XX)
            static const char *lookupTable[256] = {
                "%00", "%01", "%02", "%03", "%04", "%05", "%06", "%07",
                "%08", "%09", "%0A", "%0B", "%0C", "%0D", "%0E", "%0F",
                "%10", "%11", "%12", "%13", "%14", "%15", "%16", "%17",
                "%18", "%19", "%1A", "%1B", "%1C", "%1D", "%1E", "%1F",
                "%20", "%21", "%22", "%23", "%24", "%25", "%26", "%27",
                "%28", "%29", "%2A", "%2B", "%2C", "-", ".", "%2F",
                "0", "1", "2", "3", "4", "5", "6", "7",
                "8", "9", "%3A", "%3B", "%3C", "%3D", "%3E", "%3F",
                "%40", "A", "B", "C", "D", "E", "F", "G",
                "H", "I", "J", "K", "L", "M", "N", "O",
                "P", "Q", "R", "S", "T", "U", "V", "W",
                "X", "Y", "Z", "%5B", "%5C", "%5D", "%5E", "_",
                "%60", "a", "b", "c", "d", "e", "f", "g",
                "h", "i", "j", "k", "l", "m", "n", "o",
                "p", "q", "r", "s", "t", "u", "v", "w",
                "x", "y", "z", "%7B", "%7C", "%7D", "~", "%7F",
                "%80", "%81", "%82", "%83", "%84", "%85", "%86", "%87",
                "%88", "%89", "%8A", "%8B", "%8C", "%8D", "%8E", "%8F",
                "%90", "%91", "%92", "%93", "%94", "%95", "%96", "%97",
                "%98", "%99", "%9A", "%9B", "%9C", "%9D", "%9E", "%9F",
                "%A0", "%A1", "%A2", "%A3", "%A4", "%A5", "%A6", "%A7",
                "%A8", "%A9", "%AA", "%AB", "%AC", "%AD", "%AE", "%AF",
                "%B0", "%B1", "%B2", "%B3", "%B4", "%B5", "%B6", "%B7",
                "%B8", "%B9", "%BA", "%BB", "%BC", "%BD", "%BE", "%BF",
                "%C0", "%C1", "%C2", "%C3", "%C4", "%C5", "%C6", "%C7",
                "%C8", "%C9", "%CA", "%CB", "%CC", "%CD", "%CE", "%CF",
                "%D0", "%D1", "%D2", "%D3", "%D4", "%D5", "%D6", "%D7",
                "%D8", "%D9", "%DA", "%DB", "%DC", "%DD", "%DE", "%DF",
                "%E0", "%E1", "%E2", "%E3", "%E4", "%E5", "%E6", "%E7",
                "%E8", "%E9", "%EA", "%EB", "%EC", "%ED", "%EE", "%EF",
                "%F0", "%F1", "%F2", "%F3", "%F4", "%F5", "%F6", "%F7",
                "%F8", "%F9", "%FA", "%FB", "%FC", "%FD", "%FE", "%FF"};

            std::string result;

            // Iterate through input bytes and substitute each with its hexadecimal string
            for (unsigned char c : input)
            {
                result += lookupTable[c];
            }

            return result;
        }
    }

    domain::FetchResult OverpassAdapter::fetch(const domain::Selection &selection)
    {
        storage_.clear();
        domain::FetchResult result;

        // Finds the City objects from their CityIds to access their bounding boxes
        std::vector<const domain::City *> cities;
        for (const domain::CityId &id : selection.cities)
        {
            if (const domain::City *city = domain::findCity(catalogue_, id))
            {
                cities.push_back(city);
            }
        }

        // Filter metrics that belong to Overpass from the selection
        std::vector<const domain::Metric *> overpassMetrics;
        for (domain::MetricId id : selection.metrics)
        {
            if (const domain::Metric *metric = domain::findMetric(catalogue_, id))
            {
                if (metric->source == domain::Source::Overpass)
                {
                    overpassMetrics.push_back(metric);
                }
            }
        }

        if (cities.empty() || overpassMetrics.empty() || selection.years.empty())
        {
            return result;
        }

        // Cap the worker pool
        const int maxConcurrency = 6;
        const int totalCities = int(cities.size());
        int workerCount = maxConcurrency;

        // If fewer cities are requested than the maxConcurrency
        if (totalCities < maxConcurrency)
        {
            workerCount = totalCities;
        }

        std::atomic<int> nextCityIndex{0}; // Atomic counter so threads claim cities without contention
        std::mutex resultMutex;            // Mutex shared across worker threads to synchronize writes

        std::vector<std::thread> workers; // Spawn the worker threads
        workers.reserve(workerCount);

        // Each thread pulls cities until the queue is exhausted
        for (int w = 0; w < workerCount; w++)
        {
            workers.emplace_back([&]()
                                 {
            // Keep pulling tasks from the shared queue until no cities remain
            while (true)
            {
                // Atomically fetch the current index and increment it for the next worker
                const int idx = nextCityIndex.fetch_add(1);

                // Exit the loop once all cities have been claimed
                if (idx >= totalCities)
                {
                    break;
                }

                fetchCity(*cities[idx], overpassMetrics, selection.years, result, resultMutex);
            } });
        }

        // Block until all worker threads finish processing their assigned cities
        for (std::thread &worker : workers)
        {
            worker.join();
        }

        return result;
    }

    void OverpassAdapter::fetchCity(
        const domain::City &city,
        const std::vector<const domain::Metric *> &metrics,
        const std::vector<domain::Year> &years,
        domain::FetchResult &result,
        std::mutex &resultMutex)
    {
        // Build the bounding box
        std::string bbox = std::to_string(city.boundingBox.south) + "," +
                           std::to_string(city.boundingBox.west) + "," +
                           std::to_string(city.boundingBox.north) + "," +
                           std::to_string(city.boundingBox.east);

        std::string query = "[out:json][timeout:35];";
        std::vector<const domain::Metric *> validMetrics;

        // Creates the query with the valid metrics directly from metric->sourceRef
        for (const domain::Metric *metric : metrics)
        {
            const std::string &tag = metric->sourceRef;
            if (!tag.empty())
            {
                query += tag + "(" + bbox + "); out count;";
                validMetrics.push_back(metric);
            }
        }

        // If there are no valid metrics
        if (validMetrics.empty())
            return;

        const std::string encodedQuery = "data=" + encodeUrl(query);

        // Perform the HTTP POST with the encoded query
        const HttpResponse response = client_.post(kOverpassUrl, encodedQuery);

        // Handle the HTTP failure by registering errors for all metrics and their years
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

            // Lock the mutex while appending failures
            std::lock_guard<std::mutex> lock(resultMutex);
            for (const domain::Metric *metric : validMetrics)
            {
                for (domain::Year year : years)
                {
                    result.failures.push_back({domain::Source::Overpass, city.id, metric->id, year, reason, detail});
                }
            }
            return;
        }

        try
        {
            // Parse response body into a JSON structure
            auto json = nlohmann::json::parse(response.body);
            std::vector<int> totals;

            // Extract total count values from each element in the JSON
            if (json.contains("elements") && json.at("elements").is_array())
            {
                for (const auto &element : json.at("elements"))
                {
                    if (element.contains("tags") && element.at("tags").is_object() &&
                        element.at("tags").contains("total") && !element.at("tags").at("total").is_null())
                    {
                        const auto &totalValue = element.at("tags").at("total");
                        if (totalValue.is_string())
                        {
                            totals.push_back(std::stoi(totalValue.get<std::string>())); // Parse numeric string into a int
                        }
                        else if (totalValue.is_number_integer())
                        {
                            totals.push_back(totalValue.get<int>());
                        }
                    }
                }
            }

            // If Overpass returns fewer counts than requested metrics
            if (totals.size() < validMetrics.size())
            {
                std::lock_guard<std::mutex> lock(resultMutex);
                for (const domain::Metric *metric : validMetrics)
                {
                    for (domain::Year year : years)
                    {
                        result.failures.push_back({domain::Source::Overpass, city.id, metric->id, year, domain::FailureReason::ParseError, "Incomplete response totals"});
                    }
                }
                return;
            }


            // Lock the mutex while writing observations to storage_ and pointers to result
            std::lock_guard<std::mutex> lock(resultMutex);

            // Store valid data and replicate it across all the years, pairing the metrics and counts by index order
            for (int i = 0; i < validMetrics.size(); i++)
            {
                double value = double(totals[i]);
                for (domain::Year year : years)
                {
                    storage_.push_back({city.id, validMetrics[i]->id, year, value});
                    result.observations.push_back(&storage_.back());
                }
            }
        }
        catch (const std::exception &error)
        {
            // Lock the mutex before recording JSON parsing errors
            std::lock_guard<std::mutex> lock(resultMutex);

            // Catch JSON parsing errors
            for (const domain::Metric *metric : validMetrics)
            {
                for (domain::Year year : years)
                {
                    result.failures.push_back({domain::Source::Overpass, city.id, metric->id, year, domain::FailureReason::ParseError, error.what()});
                }
            }
        }
    }
}
