#include "data_layer/ingestion/adapter/WorldBankAdapter.h"

#include <algorithm>
#include <set>
#include <stdexcept>

#include <nlohmann/json.hpp>

namespace data_layer {

namespace {

const std::string kBaseUrl = "https://api.worldbank.org/v2/country/";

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
    // Unique country codes joined by ';' (several cities may share a country).
    std::set<std::string> countryCodes;
    for (const domain::City* city : cities) countryCodes.insert(city->countryCode);

    std::string countries;
    for (const std::string& code : countryCodes) {
        if (!countries.empty()) countries += ';';
        countries += code;
    }

    const auto [minIt, maxIt] = std::minmax_element(years.begin(), years.end());
    const std::string url = kBaseUrl + countries + "/indicator/" + metric.sourceRef +
                            "?date=" + std::to_string(static_cast<int>(*minIt)) + ":" +
                            std::to_string(static_cast<int>(*maxIt)) +
                            "&format=json&per_page=1000";

    const HttpResponse response = client_.get(url);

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
            storage_.push_back({city->id, metric.id, year, it->second});
            result.observations.push_back(&storage_.back());
        }
    }
}

WorldBankAdapter::ValueMap WorldBankAdapter::parseResponse(const std::string& body) {
    const nlohmann::json root = nlohmann::json::parse(body);

    if (!root.is_array() || root.empty()) {
        throw std::runtime_error("unexpected World Bank response structure");
    }
    if (root[0].is_object() && root[0].contains("message")) {
        throw std::runtime_error("World Bank API error: " + root[0]["message"].dump());
    }

    ValueMap values;
    if (root.size() < 2 || root[1].is_null()) {
        return values;  // valid response without data
    }
    if (!root[1].is_array()) {
        throw std::runtime_error("unexpected World Bank response structure");
    }

    for (const nlohmann::json& entry : root[1]) {
        if (entry.at("value").is_null()) continue;
        const std::string iso3 = entry.at("countryiso3code").get<std::string>();
        const int year = std::stoi(entry.at("date").get<std::string>());
        values[{iso3, year}] = entry.at("value").get<double>();
    }
    return values;
}

}