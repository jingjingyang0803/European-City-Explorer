#include "data_layer/ingestion/adapter/EurostatAdapter.h"

#include <algorithm>
#include <cctype>
#include <set>
#include <stdexcept>

#include <nlohmann/json.hpp>

namespace data_layer {

namespace {

const std::string kBaseUrl = "https://ec.europa.eu/eurostat/api/dissemination/statistics/1.0/data/";

// helper for case-insensitive comparison as dimension ids differ in casing between datasets
std::string toLower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

// Urban audit datasets ("urb_*") are indexed by city, all other datasets by country/region.
std::string geoDimensionFor(const std::string& dataset) {
    return dataset.rfind("urb_", 0) == 0 ? "cities" : "geo";
}

// Maps a city to the geo code used by the dataset's geo dimension.
// Urban audit datasets use the city code directly. All other datasets only
// know countries, so the capital's code "<country>_CAP" is derived from the city code.
std::string geoCodeFor(const domain::City& city, const std::string& geoDimension) {
    if (geoDimension == "cities") return city.eurostatCode;

    // exception: NL uses NL_DEL instead of NL_CAP
    if (city.eurostatCode == "NL001C") return "NL_DEL";

    return city.eurostatCode.substr(0, 2) + "_CAP";
}

// Records the same failure for every (city, year) combination of a metric.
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

// Reads the category index of a JSON-stat dimension as (code, position) pairs.
// JSON-stat "index" is either an array (position = array order) or an object {code: position}.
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
    // Invalidates pointers from the previous fetch()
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

    // Only handle metrics that belong to Eurostat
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
    // Split sourceRef "<dataset>?<dim>=<value>&..." into dataset and fixed filters
    const size_t queryPos = metric.sourceRef.find('?');
    const std::string dataset = metric.sourceRef.substr(0, queryPos);
    const std::string filters =
        queryPos == std::string::npos ? "" : metric.sourceRef.substr(queryPos + 1);
    const std::string geoDimension = geoDimensionFor(dataset);

    // Collect the geo codes in a set, because several cities can map to the same code
    // (e.g. two cities of one country in a country-level dataset)
    std::set<std::string> geoCodes;
    for (const domain::City* city : cities) geoCodes.insert(geoCodeFor(*city, geoDimension));

    // Build one request for all cities, covering the whole year range.
    // Years in between that were not selected are fetched too but ignored later.
    const auto [minIt, maxIt] = std::minmax_element(years.begin(), years.end());
    std::string url = kBaseUrl + dataset + "?format=JSON&lang=EN";
    if (!filters.empty()) url += "&" + filters;
    for (const std::string& code : geoCodes) url += "&" + geoDimension + "=" + code;
    url += "&sinceTimePeriod=" + std::to_string(static_cast<int>(*minIt)) +
           "&untilTimePeriod=" + std::to_string(static_cast<int>(*maxIt));

    const HttpResponse response = client_.get(url);

    // Request-level errors affect every (city, year) pair of this metric
    if (!response.error.empty()) {
        addFailures(result, metric, cities, years,
                    response.timedOut ? domain::FailureReason::Timeout : domain::FailureReason::HttpError,
                    response.error);
        return;
    }
    if (response.status != 200) {
        // Include the start of the body, since Eurostat explains errors in them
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

    // Match the parsed values against what was requested.
    // A missing value only produces a NotFound failure for that single (city, year).
    for (const domain::City* city : cities) {
        const std::string code = geoCodeFor(*city, geoDimension);
        for (domain::Year year : years) {
            const auto it = values.find({code, static_cast<int>(year)});
            if (it == values.end()) {
                result.failures.push_back({domain::Source::Eurostat, city->id, metric.id, year,
                                           domain::FailureReason::NotFound,
                                           "no value for " + code + " in " +
                                               std::to_string(static_cast<int>(year))});
                continue;
            }
            // The observation lives in storage_, the result only holds a pointer to it
            // (stable because storage_ is a deque, see header)
            storage_.push_back({city->id, metric.id, year, it->second});
            result.observations.push_back(&storage_.back());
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

    // Eurostat reports some errors with HTTP 200 and an "error" field in the body
    if (root.contains("error")) {
        throw std::runtime_error("Eurostat API error: " + root["error"].dump());
    }

    // JSON-stat layout: "id" lists the dimension names, "size" the number of
    // categories per dimension (same order), "dimension" holds the category details
    const nlohmann::json& ids = root.at("id");
    const nlohmann::json& sizes = root.at("size");
    const nlohmann::json& dimensions = root.at("dimension");
    const size_t n = ids.size();
    if (n == 0 || sizes.size() != n) {
        throw std::runtime_error("unexpected Eurostat response structure");
    }

    // The values are stored in one flat array in row-major order (last dimension varies fastest).
    // stride[i] is the step in that array when moving one category in dimension i:
    // flat index = sum over all dimensions of (category position * stride)
    std::vector<size_t> stride(n, 1);
    for (size_t i = n - 1; i > 0; --i) stride[i - 1] = stride[i] * sizes[i].get<size_t>();

    // Find the geo and time dimensions. All other dimensions have to be fixed to
    // exactly one value via sourceRef, otherwise a (geo, time) pair would not
    // identify a single value and we would silently pick an arbitrary one.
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

    // "value" is either a sparse object {flat index: value} or a dense array.
    // Entries that are absent (or null) mean "no data" for that combination.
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

    // Go through all (geo, time) combinations and look up their value in the flat array.
    // The other dimensions have size 1, so their position is always 0 and adds nothing to the index.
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