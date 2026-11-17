#include "data_layer/ingestion/adapter/EurostatAdapter.h"

#include <algorithm>
#include <cctype>
#include <set>
#include <stdexcept>

#include <nlohmann/json.hpp>

namespace data_layer {

namespace {

const std::string kBaseUrl = "https://ec.europa.eu/eurostat/api/dissemination/statistics/1.0/data/";

std::string toLower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string geoDimensionFor(const std::string& dataset) {
    return dataset.rfind("urb_", 0) == 0 ? "cities" : "geo";
}

std::string geoCodeFor(const domain::City& city, const std::string& geoDimension) {
    if (geoDimension == "cities") return city.eurostatCode;
    if (city.eurostatCode == "NL001C") return "NL_DEL";
    return city.eurostatCode.substr(0, 2) + "_CAP";
}

void addFailures(domain::FetchResult& result,
                 const domain::Metric& metric,
                 const std::vector<const domain::City*>& cities,
                 const std::vector<domain::Year>& years,
                 domain::FailureReason reason,
                 const std::string& detail) {
    for (const domain::City* city : cities) {
        for (domain::Year year : years) {
            result.failures.push_back(
                {domain::Source::Eurostat, city->id, metric.id, year, reason, detail});
        }
    }
}

std::vector<std::pair<std::string, size_t>> categoryPositions(const nlohmann::json& dimension) {
    const nlohmann::json& index = dimension.at("category").at("index");
    std::vector<std::pair<std::string, size_t>> positions;
    if (index.is_array()) {
        for (size_t i = 0; i < index.size(); ++i) {
            positions.emplace_back(index[i].get<std::string>(), i);
        }
    } else {
        for (auto it = index.begin(); it != index.end(); ++it) {
            positions.emplace_back(it.key(), it.value().get<size_t>());
        }
    }
    return positions;
}

}

domain::FetchResult EurostatAdapter::fetch(const domain::Selection& selection) {
    storage_.clear();
    domain::FetchResult result;

    std::vector<const domain::City*> cities;
    for (const domain::CityId& id : selection.cities) {
        if (const domain::City* city = domain::findCity(catalogue_, id)) {
            cities.push_back(city);
        }
    }
    if (cities.empty() || selection.years.empty()) {
        return result;
    }

    for (const domain::MetricId& metricId : selection.metrics) {
        const domain::Metric* metric = domain::findMetric(catalogue_, metricId);
        if (metric && metric->source == domain::Source::Eurostat) {
            fetchMetric(*metric, cities, selection.years, result);
        }
    }
    return result;
}

void EurostatAdapter::fetchMetric(
        const domain::Metric& metric,
        const std::vector<const domain::City*>& cities,
        const std::vector<domain::Year>& years,
        domain::FetchResult& result) {
    const size_t queryPos = metric.sourceRef.find('?');
    const std::string dataset = metric.sourceRef.substr(0, queryPos);
    const std::string filters =
        queryPos == std::string::npos ? "" : metric.sourceRef.substr(queryPos + 1);
    const std::string geoDimension = geoDimensionFor(dataset);

    std::set<std::string> geoCodes;
    for (const domain::City* city : cities) geoCodes.insert(geoCodeFor(*city, geoDimension));

    const auto [minIt, maxIt] = std::minmax_element(years.begin(), years.end());
    const bool useHistoricalFallback = (geoDimension == "cities");
    int queryStartYear = int(*minIt);
    if (useHistoricalFallback && queryStartYear > 2018)
    {
        queryStartYear = 2018;
    }

    std::string url = kBaseUrl + dataset + "?format=JSON&lang=EN";
    if (!filters.empty())
    {
        url += "&" + filters;
    }
    for (const std::string &code : geoCodes)
    {
        url += "&" + geoDimension + "=" + code;
    }
    url += "&sinceTimePeriod=" + std::to_string(queryStartYear) +
           "&untilTimePeriod=" + std::to_string(int(*maxIt));

    const HttpResponse response = client_.get(url);

    if (!response.error.empty()) {
        addFailures(result, metric, cities, years,
                    response.timedOut ? domain::FailureReason::Timeout : domain::FailureReason::HttpError,
                    response.error);
        return;
    }
    if (response.status != 200) {
        addFailures(result, metric, cities, years, domain::FailureReason::HttpError,
                    "HTTP status " + std::to_string(response.status) + ": " + response.body.substr(0, 200));
        return;
    }

    ValueMap values;
    try {
        values = parseResponse(response.body, geoDimension);
    } catch (const std::exception& e) {
        addFailures(result, metric, cities, years, domain::FailureReason::ParseError, e.what());
        return;
    }

    for (const domain::City *city : cities)
    {
        const std::string code = geoCodeFor(*city, geoDimension);

        for (domain::Year year : years)
        {
            const int targetYear = int(year);
            bool found = false;
            double finalValue = 0.0;

            // Check if Eurostat has an exact value for the requested year
            const auto exactIt = values.find({code, targetYear});
            if (exactIt != values.end())
            {
                finalValue = exactIt->second;
                found = true;
            }
            else if (useHistoricalFallback)
            {
                // Fall back to the most recent available year back to 2018
                for (int fallbackYear = targetYear - 1; fallbackYear >= 2018; --fallbackYear)
                {
                    const auto fallbackIt = values.find({code, fallbackYear});
                    if (fallbackIt != values.end())
                    {
                        finalValue = fallbackIt->second;
                        found = true;
                        break;
                    }
                }
            }

            // Record a NotFound failure if no value exists in the target or fallback range
            if (!found)
            {
                const std::string detail = "no value for " + code + " in " + std::to_string(targetYear);
                result.failures.push_back({domain::Source::Eurostat, city->id, metric.id, year, domain::FailureReason::NotFound, detail});
            }
            else
            {
                // Store the valid observation and append its pointer to the result
                storage_.push_back({city->id, metric.id, year, finalValue});
                result.observations.push_back(&storage_.back());
            }
        }
    }
}

EurostatAdapter::ValueMap EurostatAdapter::parseResponse(
        const std::string& body,
        const std::string& geoDimension) {
    const nlohmann::json root = nlohmann::json::parse(body);

    if (!root.is_object()) {
        throw std::runtime_error("unexpected Eurostat response structure");
    }
    if (root.contains("error")) {
        throw std::runtime_error("Eurostat API error: " + root["error"].dump());
    }

    const nlohmann::json& ids = root.at("id");
    const nlohmann::json& sizes = root.at("size");
    const nlohmann::json& dimensions = root.at("dimension");
    const size_t n = ids.size();
    if (n == 0 || sizes.size() != n) {
        throw std::runtime_error("unexpected Eurostat response structure");
    }

    std::vector<size_t> stride(n, 1);
    for (size_t i = n - 1; i > 0; --i) stride[i - 1] = stride[i] * sizes[i].get<size_t>();

    int geoIdx = -1;
    int timeIdx = -1;
    for (size_t i = 0; i < n; ++i) {
        const std::string id = toLower(ids[i].get<std::string>());
        if (id ==  toLower(geoDimension)) {
            geoIdx = static_cast<int>(i);
        } else if (id == "time" || id == "time_period") {
            timeIdx = static_cast<int>(i);
        } else if (sizes[i].get<size_t>() > 1) {
            throw std::runtime_error("dimension '" + id + "' has several values, pin it in sourceRef");
        }
    }
    if (geoIdx < 0 || timeIdx < 0) {
        throw std::runtime_error("response has no '" + geoDimension + "' or time dimension");
    }

    const nlohmann::json values = root.value("value", nlohmann::json::object());
    auto valueAt = [&values](size_t flat) -> const nlohmann::json* {
        if (values.is_object()) {
            const auto it = values.find(std::to_string(flat));
            return it == values.end() ? nullptr : &*it;
        }
        if (values.is_array() && flat < values.size()) return &values[flat];
        return nullptr;
    };

    const auto geoCategories = categoryPositions(dimensions.at(ids[geoIdx].get<std::string>()));
    const auto timeCategories = categoryPositions(dimensions.at(ids[timeIdx].get<std::string>()));

    ValueMap result;
    for (const auto& [code, geoPos] : geoCategories) {
        for (const auto& [timeLabel, timePos] : timeCategories) {
            const nlohmann::json* value = valueAt(geoPos * stride[geoIdx] + timePos * stride[timeIdx]);
            if (!value || value->is_null()) continue;
            result[{code, std::stoi(timeLabel)}] = value->get<double>();
        }
    }
    return result;
}

}