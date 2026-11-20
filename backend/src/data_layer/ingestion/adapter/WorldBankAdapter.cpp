#include "data_layer/ingestion/adapter/WorldBankAdapter.h"

#include <algorithm>
#include <set>
#include <stdexcept>

#include <nlohmann/json.hpp>

namespace data_layer {

namespace {

const std::string kBaseUrl = "https://api.worldbank.org/v2/country/";

// Records the same failure for every (city, year) combination of a metric (used when a request fails as a whole).
void addFailures(
        domain::FetchResult& result,
        const domain::Metric& metric,
        const std::vector<const domain::City*>& cities,
        const std::vector<domain::Year>& years,
        domain::FailureReason reason,
        const std::string& detail) {
    for (const domain::City* city : cities) {
        for (domain::Year year : years) {
            result.failures.push_back({domain::Source::WorldBank, city->id, metric.id, year, reason, detail});
        }
    }
}

}

domain::FetchResult WorldBankAdapter::fetch(const domain::Selection& selection) {
    // Invalidates all observation pointers from the previous fetch
    storage_.clear();
    domain::FetchResult result;

    // Resolve city ids to catalogue entries (unknown ids are skipped silently)
    std::vector<const domain::City*> cities;
    for (const domain::CityId& id : selection.cities) {
        if (const domain::City* city = domain::findCity(catalogue_, id)) {
            cities.push_back(city);
        }
    }
    if (cities.empty() || selection.years.empty()) {
        return result;
    }

    // Only handle metrics that belong to the World Bank
    for (const domain::MetricId& metricId : selection.metrics) {
        const domain::Metric* metric = domain::findMetric(catalogue_, metricId);
        if (metric && metric->source == domain::Source::WorldBank) {
            fetchMetric(*metric, cities, selection.years, result);
        }
    }
    return result;
}

void WorldBankAdapter::fetchMetric(const domain::Metric& metric,
                                   const std::vector<const domain::City*>& cities,
                                   const std::vector<domain::Year>& years,
                                   domain::FetchResult& result) {
    // The World Bank delivers country-level data, so cities are reduced to their countries.
    // Codes go into a set and are joined by ';' (API's syntax for multiple countries in one request)
    std::set<std::string> countryCodes;
    for (const domain::City* city : cities) countryCodes.insert(city->countryCode);

    std::string countries;
    for (const std::string& code : countryCodes) {
        if (!countries.empty()) countries += ';';
        countries += code;
    }

    // One request for all countries and the whole year range.
    const auto [minIt, maxIt] = std::minmax_element(years.begin(), years.end());
    const std::string url = kBaseUrl + countries + "/indicator/" + metric.sourceRef +
                            "?date=" + std::to_string(static_cast<int>(*minIt)) + ":" +
                            std::to_string(static_cast<int>(*maxIt)) +
                            "&format=json&per_page=1000";

    const HttpResponse response = client_.get(url);

    // Request-level errors affect every (city, year) pair of this metric
    if (!response.error.empty()) {
        addFailures(result, metric, cities, years,
                    response.timedOut ? domain::FailureReason::Timeout : domain::FailureReason::HttpError,
                    response.error);
        return;
    }
    if (response.status != 200) {
        addFailures(result, metric, cities, years, domain::FailureReason::HttpError,
                    "HTTP status " + std::to_string(response.status));
        return;
    }

    ValueMap values;
    try {
        values = parseResponse(response.body);
    } catch (const std::exception& e) {
        addFailures(result, metric, cities, years, domain::FailureReason::ParseError, e.what());
        return;
    }

    // Match the parsed values against what was requested.
    // A missing value only produces a NotFound failure for that single (city, year) combination.
    for (const domain::City* city : cities) {
        for (domain::Year year : years) {
            const auto it = values.find({city->countryCode, static_cast<int>(year)});
            if (it == values.end()) {
                result.failures.push_back({domain::Source::WorldBank, city->id, metric.id, year,
                                           domain::FailureReason::NotFound,
                                           "no value for " + city->countryCode + " in " +
                                               std::to_string(static_cast<int>(year))});
                continue;
            }

            // The observation lives in storage_, the result only holds a pointer to it
            storage_.push_back({city->id, metric.id, year, it->second});
            result.observations.push_back(&storage_.back());
        }
    }
}

WorldBankAdapter::ValueMap WorldBankAdapter::parseResponse(const std::string& body) {
    const nlohmann::json root = nlohmann::json::parse(body);

    // Successful responses look like [metadata, [entries...]].
    // Errors come back as a one-element array [{"message": [...]}].
    if (!root.is_array() || root.empty()) {
        throw std::runtime_error("unexpected World Bank response structure");
    }
    if (root[0].is_object() && root[0].contains("message")) {
        throw std::runtime_error("World Bank API error: " + root[0]["message"].dump());
    }

    // No data entries (missing or null) is a valid answer (e.g. for a year range without data)
    ValueMap values;
    if (root.size() < 2 || root[1].is_null()) {
        return values;  // valid response without data
    }
    if (!root[1].is_array()) {
        throw std::runtime_error("unexpected World Bank response structure");
    }

    // The API returns null for years without data, those are skipped.
    // Entries are keyed by ISO code (country code)
    for (const nlohmann::json& entry : root[1]) {
        if (entry.at("value").is_null()) continue;
        const std::string iso3 = entry.at("countryiso3code").get<std::string>();
        const int year = std::stoi(entry.at("date").get<std::string>());
        values[{iso3, year}] = entry.at("value").get<double>();
    }
    return values;
}

}