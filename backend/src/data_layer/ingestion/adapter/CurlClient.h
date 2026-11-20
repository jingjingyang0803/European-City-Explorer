#pragma once

#include <string>

namespace data_layer {

/**
 * @brief Result of an HTTP request.
 *
 * Network-level failures are reported via @c error / @c timedOut instead of exceptions.
 */
struct HttpResponse {
    long status{};
    std::string body;
    std::string error;
    bool timedOut{};
};

/**
 * @brief Thin libcurl wrapper for synchronous HTTP GET and POST requests.
 *
 * Network errors are not thrown but stored inside the returned HttpResponse (error, timedOut).
 * Note that a non-2xx HTTP status is not an error here; callers must check HttpResponse::status.
 */
class CurlClient {
public:
    /**
     * @brief Constructs the client and initialises libcurl globally (once per process).
     */
    CurlClient();
    virtual ~CurlClient() = default;

    /**
     * @brief Sends an HTTP GET request.
     * @param url Full request URL.
     * @return Response with status and body, or error information on network failure.
     */
    HttpResponse get(const std::string& url) const;

    /**
     * @brief Sends an HTTP POST request.
     * @param url Full request URL.
     * @param body Request body, sent as-is.
     * @return Response with status and body, or error information on network failure.
     */
    HttpResponse post(const std::string& url, const std::string& body) const;
};

}