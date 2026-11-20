#include "data_layer/ingestion/adapter/CurlClient.h"

#include <memory>
#include <stdexcept>

#include <curl/curl.h>

namespace data_layer
{

    namespace internal
    {

        /**
         * @brief libcurl write callback that appends received data to a std::string.
         * @param data Pointer to the received chunk (not null-terminated).
         * @param size Size of one element in bytes.
         * @param count Number of elements.
         * @param userData Pointer to the destination std::string.
         * @return Number of bytes handled; anything else makes libcurl abort the transfer.
         */
        size_t writeCallback(char *data, size_t size, size_t count, void *userData)
        {
            auto *body = static_cast<std::string *>(userData);

            // data is not null-terminated, so the length must be passed explicitly
            body->append(data, size * count);

            // Returning anything other than the number of bytes consumed makes libcurl abort
            return size * count;
        }

        /**
         * @brief Performs a single HTTP request with libcurl (GET, or POST if postBody is set).
         *
         * Follows redirects and applies connect (10 s) and total (45 s) timeouts.
         * Failures are stored in the returned HttpResponse instead of being thrown.
         * @param url Full request URL.
         * @param postBody Request body for POST, or nullptr for GET.
         * @return Response with status and body, or error information on failure.
         */
        HttpResponse call(const std::string &url, const std::string *postBody)
        {
            HttpResponse response;

            // curl_easy_cleanup runs on every return path, including early returns
            std::unique_ptr<CURL, decltype(&curl_easy_cleanup)> handle(curl_easy_init(), &curl_easy_cleanup);
            if (!handle)
            {
                response.error = "curl_easy_init failed";
                return response;
            }

            curl_easy_setopt(handle.get(), CURLOPT_URL, url.c_str());
            curl_easy_setopt(handle.get(), CURLOPT_FOLLOWLOCATION, 1L);
            curl_easy_setopt(handle.get(), CURLOPT_USERAGENT, "CityExplorer/1.0");

             // Collect the response body directly into response.body
            curl_easy_setopt(handle.get(), CURLOPT_WRITEFUNCTION, writeCallback);
            curl_easy_setopt(handle.get(), CURLOPT_WRITEDATA, &response.body);

            curl_easy_setopt(handle.get(), CURLOPT_NOSIGNAL, 1L);        // Disable signals so timeouts remain thread-safe across concurrent requests
            curl_easy_setopt(handle.get(), CURLOPT_CONNECTTIMEOUT, 10L); // Abort if establishing the connection takes longer than 10 seconds
            curl_easy_setopt(handle.get(), CURLOPT_TIMEOUT, 45L);        // Abort the entire HTTP transfer if it exceeds 45 seconds

            if (postBody)
            {
                curl_easy_setopt(handle.get(), CURLOPT_POST, 1L);

                // libcurl does not copy the data: postBody must stay alive until curl_easy_perform returns
                curl_easy_setopt(handle.get(), CURLOPT_POSTFIELDS, postBody->c_str());

                // Explicit size, so libcurl does not rely on strlen (body may contain '\0')
                curl_easy_setopt(handle.get(), CURLOPT_POSTFIELDSIZE, static_cast<long>(postBody->size()));
            }

            CURLcode code = curl_easy_perform(handle.get());
            if (code != CURLE_OK)
            {
                // Network-level failure reported via the response instead of an exception (status stays 0 in this case)
                response.error = curl_easy_strerror(code);
                response.timedOut = (code == CURLE_OPERATION_TIMEDOUT);
                return response;
            }

            curl_easy_getinfo(handle.get(), CURLINFO_RESPONSE_CODE, &response.status);
            return response;
        }

    }

    CurlClient::CurlClient()
    {
        static const CURLcode init = curl_global_init(CURL_GLOBAL_DEFAULT);
    }

    HttpResponse CurlClient::get(const std::string &url) const
    {
        // nullptr = no body -> plain GET
        return internal::call(url, nullptr);
    }

    HttpResponse CurlClient::post(const std::string &url, const std::string &body) const
    {
        return internal::call(url, &body);
    }

}