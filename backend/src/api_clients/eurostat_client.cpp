// api_clients/eurostat_client.cpp
#include "eurostat_client.hpp"

#include <curl/curl.h>

#include <memory>
#include <stdexcept>

namespace eurostat {

using json = nlohmann::json;

static const char *kBaseUrl =
    "https://ec.europa.eu/eurostat/api/dissemination/statistics/1.0/data/";

// ---------------------------------------------------------------------------
// URL building
// ---------------------------------------------------------------------------

std::string build_url(const std::string &dataset, const Filters &filters)
{
    std::string url = kBaseUrl + dataset + "?format=JSON&lang=EN";
    for (const auto &kv : filters) {
        // Dataset and filter values are plain codes (letters, digits, '_', '-').
        // If you ever pass free text, escape it with curl_easy_escape first.
        url += "&" + kv.first + "=" + kv.second;
    }
    return url;
}

// ---------------------------------------------------------------------------
// HTTP (libcurl)
// ---------------------------------------------------------------------------

// libcurl calls this with each chunk of the response; we append it to a string.
static size_t write_cb(char *data, size_t size, size_t nmemb, void *userdata)
{
    auto *out = static_cast<std::string *>(userdata);
    out->append(data, size * nmemb);
    return size * nmemb;  // returning anything else tells curl to abort
}

std::string http_get(const std::string &url)
{
    // unique_ptr with a custom deleter: curl_easy_cleanup runs on every exit path.
    std::unique_ptr<CURL, decltype(&curl_easy_cleanup)> curl(curl_easy_init(), curl_easy_cleanup);
    if (!curl) {
        throw std::runtime_error("curl_easy_init failed");
    }

    std::string body;
    curl_easy_setopt(curl.get(), CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl.get(), CURLOPT_WRITEFUNCTION, write_cb);
    curl_easy_setopt(curl.get(), CURLOPT_WRITEDATA, &body);
    curl_easy_setopt(curl.get(), CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl.get(), CURLOPT_TIMEOUT, 120L);
    curl_easy_setopt(curl.get(), CURLOPT_ACCEPT_ENCODING, "");  // allow compressed responses
    curl_easy_setopt(curl.get(), CURLOPT_USERAGENT, "city-metrics/0.1");

    const CURLcode rc = curl_easy_perform(curl.get());
    if (rc != CURLE_OK) {
        throw std::runtime_error(std::string("request failed: ") + curl_easy_strerror(rc));
    }

    long http_status = 0;
    curl_easy_getinfo(curl.get(), CURLINFO_RESPONSE_CODE, &http_status);
    if (http_status != 200) {
        throw std::runtime_error("HTTP " + std::to_string(http_status) + ": " + body.substr(0, 300));
    }
    return body;
}

// ---------------------------------------------------------------------------
// JSON-stat decoding
// ---------------------------------------------------------------------------
//
// A JSON-stat dataset is a flattened n-dimensional array:
//   "id"        dimension names, in storage order, e.g. ["freq","unit","geo","time"]
//   "size"      how many categories each dimension has, same order
//   "dimension" for each dimension, which category code sits at which position
//   "value"     map (or array) from flat index to number; absent = no data
//   "status"    map from flat index to flag string
// The flat index is row-major: the LAST dimension varies fastest.

std::vector<Observation> decode_jsonstat(const json &doc)
{
    if (!doc.contains("id") || !doc.contains("size") || !doc.contains("value")) {
        throw std::runtime_error("not a JSON-stat dataset (asynchronous or error response?)");
    }

    const json &ids   = doc.at("id");
    const json &sizes = doc.at("size");
    const size_t n_dims = ids.size();

    std::vector<std::string> dim_names(n_dims);
    std::vector<size_t>      dim_sizes(n_dims);
    std::vector<std::vector<std::string>> codes(n_dims);   // codes[d][position] = category code

    for (size_t d = 0; d < n_dims; ++d) {
        dim_names[d] = ids[d].get<std::string>();
        dim_sizes[d] = sizes[d].get<size_t>();
        if (dim_sizes[d] == 0) {
            return {};  // an empty dimension means an empty dataset
        }
        codes[d].resize(dim_sizes[d]);

        const json &index = doc.at("dimension").at(dim_names[d]).at("category").at("index");
        if (index.is_object()) {
            // {"AT001C": 0, "BE001C": 1, ...}: code -> position
            for (auto it = index.begin(); it != index.end(); ++it) {
                codes[d].at(it.value().get<size_t>()) = it.key();
            }
        } else {
            // JSON-stat also allows a plain array of codes, already in position order
            for (size_t p = 0; p < index.size(); ++p) {
                codes[d].at(p) = index[p].get<std::string>();
            }
        }
    }

    const json status = doc.contains("status") ? doc.at("status") : json::object();

    std::vector<Observation> out;

    // Turns (flat index, value) into one Observation.
    auto emit = [&](size_t flat, const json &cell) {
        if (cell.is_null()) {
            return;  // no data at this position
        }
        Observation obs;
        obs.value = cell.get<double>();

        // Un-flatten: peel off one dimension at a time, last one first.
        size_t rest = flat;
        for (size_t d = n_dims; d-- > 0;) {
            obs.dims[dim_names[d]] = codes[d].at(rest % dim_sizes[d]);
            rest /= dim_sizes[d];
        }

        if (status.is_object()) {
            auto it = status.find(std::to_string(flat));
            if (it != status.end() && it->is_string()) {
                obs.status = it->get<std::string>();
            }
        }
        out.push_back(std::move(obs));
    };

    const json &values = doc.at("value");
    if (values.is_object()) {
        // Sparse form: {"0": 108.9, "5": 77.2, ...}
        for (auto it = values.begin(); it != values.end(); ++it) {
            emit(std::stoull(it.key()), it.value());
        }
    } else if (values.is_array()) {
        // Dense form: [108.9, null, 77.2, ...]
        for (size_t flat = 0; flat < values.size(); ++flat) {
            emit(flat, values[flat]);
        }
    }
    return out;
}

// ---------------------------------------------------------------------------

std::vector<Observation> fetch_dataset(const std::string &dataset, const Filters &filters)
{
    const std::string body = http_get(build_url(dataset, filters));
    return decode_jsonstat(json::parse(body));
}

}  // namespace eurostat
