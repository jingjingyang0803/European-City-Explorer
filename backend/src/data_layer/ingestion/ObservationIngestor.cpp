#include "ObservationIngestor.h"
#include "domain/Selection.h"

#include <vector>

namespace data_layer {

void ObservationIngestor::ingest(const domain::Selection& selection){
    // every adapter receives the full selection and filters for its own source
    for(auto &adapter : adapters_){
      
        domain::FetchResult result = adapter->fetch(selection);

        // the result only points into the adapter's internal storage, which is cleared on the next fetch()
        // therefore the observations need to be copied so the cache owns them.
        std::vector<domain::Observation> observations;
        observations.reserve(result.observations.size());
        for (const domain::Observation* observation : result.observations) {
            observations.push_back(*observation);
        }

        writer_.store(std::move(observations));
        writer_.recordFailures(std::move(result.failures));
    }
}

}