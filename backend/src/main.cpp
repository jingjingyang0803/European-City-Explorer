// main.cpp: fetch one small slice of a Eurostat dataset and print it.
#include <curl/curl.h>
#include <iostream>
#include "eurostat_client.hpp"
#include <httplib.h>


//saved prev main code
void what_you_had(){
    httplib::Server server;

    server.Get("/api/example", [](const httplib::Request&, httplib::Response& response) {
        response.status = 200;
        response.set_content(R"({"content": "example"})", "application/json");
    });


    std::cout << "Listening on http://localhost:8080\n";
    server.listen("127.0.0.1", 8080);
}


int main()
{
    curl_global_init(CURL_GLOBAL_DEFAULT);   // once per program, before any request

    int rc = 0;
    try {
        // Population density (DEMO_R_D3DENS), EU27 aggregate, year 2022: a tiny, known-good query.
        // Swap in a city-statistics dataset code and its filters once you have them.
        const auto rows = eurostat::fetch_dataset(
            "DEMO_R_D3DENS",
            {{"geo", "EU27_2020"}, {"time", "2022"}});

        for (const auto &o : rows) {
            std::cout << o.dims.at("geo") << "  "
                      << o.dims.at("time") << "  "
                      << o.value << "  [" << o.status << "]\n";
        }
        std::cout << rows.size() << " observation(s)\n";
    } catch (const std::exception &e) {
        std::cerr << "error: " << e.what() << "\n";
        rc = 1;
    }

    curl_global_cleanup();
    return rc;
}
