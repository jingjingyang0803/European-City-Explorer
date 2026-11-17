#include "data_layer/ingestion/adapter/CurlClient.h"

#include <memory>
#include <stdexcept>

#include <curl/curl.h>

namespace data_layer
{

    namespace internal
    {

        size_t writeCallback(char *data, size_t size, size_t count, void *userData)
        {
            auto *body = static_cast<std::string *>(userData);
            body->append(data, size * count);
            return size * count;
        }

        HttpResponse call(const std::string &url, const std::string *postBody)
        {
            HttpResponse response;

            std::unique_ptr<CURL, decltype(&curl_easy_cleanup)> handle(curl_easy_init(), &curl_easy_cleanup);
            if (!handle)
            {
                response.error = "curl_easy_init failed";
                return response;
            }

            curl_easy_setopt(handle.get(), CURLOPT_URL, url.c_str());
            curl_easy_setopt(handle.get(), CURLOPT_FOLLOWLOCATION, 1L);
            curl_easy_setopt(handle.get(), CURLOPT_USERAGENT, "CityExplorer/1.0");
            curl_easy_setopt(handle.get(), CURLOPT_WRITEFUNCTION, writeCallback);
            curl_easy_setopt(handle.get(), CURLOPT_WRITEDATA, &response.body);
            curl_easy_setopt(handle.get(), CURLOPT_NOSIGNAL, 1L);        // Disable signals so timeouts remain thread-safe across concurrent requests
            curl_easy_setopt(handle.get(), CURLOPT_CONNECTTIMEOUT, 10L); // Abort if establishing the connection takes longer than 10 seconds
            curl_easy_setopt(handle.get(), CURLOPT_TIMEOUT, 45L);        // Abort the entire HTTP transfer if it exceeds 45 seconds

            if (postBody)
            {
                curl_easy_setopt(handle.get(), CURLOPT_POST, 1L);
                curl_easy_setopt(handle.get(), CURLOPT_POSTFIELDS, postBody->c_str());
                curl_easy_setopt(handle.get(), CURLOPT_POSTFIELDSIZE, static_cast<long>(postBody->size()));
            }

            CURLcode code = curl_easy_perform(handle.get());
            if (code != CURLE_OK)
            {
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
        return internal::call(url, nullptr);
    }

    HttpResponse CurlClient::post(const std::string &url, const std::string &body) const
    {
        return internal::call(url, &body);
    }

}