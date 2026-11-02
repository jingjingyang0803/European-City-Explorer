#include "data_layer/ingestion/adapter/CurlClient.h"
#include "data_layer/ingestion/adapter/EurostatAdapter.h"
#include "data_layer/ingestion/adapter/WorldBankAdapter.h"
#include "domain/Catalogue.h"

#include <iostream>

#include <httplib.h>

static void printResult(const std::string& name, const domain::FetchResult& result) {
    std::cout << "=== " << name << ": " << result.observations.size() << " observations, "
              << result.failures.size() << " failures ===\n";
    for (const domain::Observation* o : result.observations) {
        std::cout << o->cityId << "\t" << o->metricId << "\t"
                  << static_cast<int>(o->year) << "\t" << o->value << "\n";
    }
    for (const domain::SourceFailure& f : result.failures) {
        std::cout << "FAIL " << f.city << "\t" << f.metric << "\t" << static_cast<int>(f.year)
                  << "\t" << static_cast<int>(f.reason) << "\t" << f.detail << "\n";
    }
}

int main() {
    // httplib::Server server;
    // server.Get("/api/example", [](const httplib::Request&, httplib::Response& response) {
    //     response.status = 200;
    //     response.set_content(R"({"content": "example"})", "application/json");
    // });
    // // registerCityRoutes(server);
    // std::cout << "Listening on http://localhost:8080\n";
    // if (!server.listen("127.0.0.1", 8080)) return 1;

    const domain::Catalogue catalogue =
        domain::loadCatalogue("backend/src/config/cities.json", "backend/src/config/metrics.json");
    const data_layer::CurlClient client;
    const domain::Selection selection = domain::getFullSelection(catalogue);

    data_layer::WorldBankAdapter worldBank(catalogue, client);
    printResult("worldbank", worldBank.fetch(selection));

    data_layer::EurostatAdapter eurostat(catalogue, client);
    printResult("eurostat", eurostat.fetch(selection));
}
