#include "data_layer/ingestion/adapter/CurlClient.h"
#include "data_layer/ingestion/adapter/EurostatAdapter.h"
#include "data_layer/ingestion/adapter/WorldBankAdapter.h"
#include "data_layer/ingestion/adapter/OverpassAdapter.h"
#include "data_layer/ingestion/adapter/OpenMeteoAdapter.h"
#include "data_layer/ingestion/adapter/OpenAlexAdapter.h"
#include "data_layer/ingestion/ObservationIngestor.h"
#include "data_layer/provision/ObservationProvider.h"
#include "data_layer/storage/ObservationCache.h"
#include "http_layer/CityRoutes.h"
#include "domain/Catalogue.h"

#include <iostream>
#include <memory>
#include <vector>

#include <httplib.h>

#include <thread>
#include <atomic>
#include <chrono>

// helper function for printing fetch results
static void printResult(const std::string& name, const domain::FetchResult& result) {
    std::cout << "=== " << name << ": " << result.observations.size() << " observations, " << result.failures.size() << " failures ===\n";

    // printing observations
    for (const domain::Observation* o : result.observations) {
        std::cout << o->cityId << "\t" << o->metricId << "\t" << static_cast<int>(o->year) << "\t" << o->value << "\n";
    }

    // printing failures
    for (const domain::SourceFailure& f : result.failures) {
        std::cout << "FAIL " << f.city << "\t" << f.metric << "\t" << static_cast<int>(f.year) << "\t" << static_cast<int>(f.reason) << "\t" << f.detail << "\n";
    }
}

// Assuming 'ingestor' and 'selection' are available in your scope
void run_ingestion_with_spinner(data_layer::ObservationIngestor& ingestor, const domain::Selection& selection) {

    std::atomic<bool> is_finished(false);

    std::thread background_task([&]() {
        ingestor.ingest(selection);
        is_finished = true; // Signal the main thread that we are done
    });

    std::vector<char> spinner = {'|', '/', '-', '\\'};
    int i = 0;

    while (!is_finished) {
        std::cout << "\rLoading external sources please wait.. " << spinner[i] << std::flush;
        i = (i + 1) % spinner.size();
        
        // Control the spin speed
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    background_task.join();

    std::cout << "\rIngestion complete!                  \n";
}

int main() {
    // ingesting data into the cache
    const domain::Catalogue catalogue = domain::loadCatalogue("backend/src/config/cities.json", "backend/src/config/metrics.json");

    const data_layer::CurlClient client;

    data_layer::ObservationCache cache;

    std::vector<std::unique_ptr<data_layer::ISourceAdapter>> adapters;
    adapters.push_back(std::make_unique<data_layer::WorldBankAdapter>(catalogue, client));
    adapters.push_back(std::make_unique<data_layer::EurostatAdapter>(catalogue, client));
    adapters.push_back(std::make_unique<data_layer::OverpassAdapter>(catalogue, client));
    adapters.push_back(std::make_unique<data_layer::OpenMeteoAdapter>(catalogue, client));
    adapters.push_back(std::make_unique<data_layer::OpenAlexAdapter>(catalogue, client));

    data_layer::ObservationIngestor ingestor(cache, std::move(adapters));

    const domain::Selection selection = domain::getFullSelection(catalogue);
    
    //ingestor.ingest(selection);
    run_ingestion_with_spinner(ingestor, selection);

    const data_layer::ObservationProvider provider(cache);

    const domain::FetchResult result = provider.getObservations(selection);
    printResult("cache", result);


    // starting http server
    service_layer::CityExplorerFacade cityService(catalogue, provider);
    std::cout << "Starting Server.." << std::endl;
    httplib::Server server;
    registerCityRoutes(server, cityService);
    std::cout << "Listening on http://localhost:8080\n";
    if (!server.listen("127.0.0.1", 8080)) return 1;
}
