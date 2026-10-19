// api_clients/eurostat_client.hpp
//
// Minimal client for Eurostat's public statistics API (no API key needed).
// The API answers in JSON-stat 2.0; decode_jsonstat() flattens that into rows.
#pragma once

#include <map>
#include <string>
#include <utility>
#include <vector>

#include <nlohmann/json.hpp>

namespace eurostat {

// One data cell: every dimension of the dataset pinned to one category code.
struct Observation {
    std::map<std::string, std::string> dims;  // e.g. {"geo": "EU27_2020", "time": "2022", ...}
    double      value = 0.0;
    std::string status;                       // Eurostat flags such as "p" (provisional); empty if none
};

// Query filters as key/value pairs. A vector (not a map) because the API
// accepts repeated keys, e.g. time=2020&time=2021.
using Filters = std::vector<std::pair<std::string, std::string>>;

// Builds the statistics-API URL for a dataset code and filters. No network.
std::string build_url(const std::string &dataset, const Filters &filters);

// GETs a URL and returns the response body.
// Throws std::runtime_error on transport errors or a non-200 HTTP status.
// The program must call curl_global_init() once before the first request.
std::string http_get(const std::string &url);

// Flattens a JSON-stat 2.0 response into observations. No network, so it can
// be unit-tested against a saved response. Positions with no data produce no row.
std::vector<Observation> decode_jsonstat(const nlohmann::json &doc);

// build_url + http_get + JSON parse + decode_jsonstat.
std::vector<Observation> fetch_dataset(const std::string &dataset, const Filters &filters);

}  // namespace eurostat
