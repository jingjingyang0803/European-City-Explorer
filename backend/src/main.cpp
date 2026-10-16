#include <iostream>
#include <httplib.h>

int main() {
    httplib::Server server;

    server.Get("/api/example", [](const httplib::Request&, httplib::Response& response) {
        response.status = 200;
        response.set_content(R"({"content": "example"})", "application/json");
    });


    std::cout << "Listening on http://localhost:8080\n";
    server.listen("127.0.0.1", 8080);
}