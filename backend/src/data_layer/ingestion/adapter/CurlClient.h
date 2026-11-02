#pragma once

#include <string>

namespace data_layer {

struct HttpResponse {
    long status{};
    std::string body;
    std::string error;
    bool timedOut{};
};

//Libcurl wrapper: network errors are not thrown but stored inside the HttpResponse (error and status)
class CurlClient {
public:
    CurlClient();
    virtual ~CurlClient() = default;

    HttpResponse get(const std::string& url) const;
    HttpResponse post(const std::string& url, const std::string& body) const;
};

}