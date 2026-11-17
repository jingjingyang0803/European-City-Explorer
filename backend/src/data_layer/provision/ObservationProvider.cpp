#include "data_layer/provision/ObservationProvider.h"
#include "data_layer/storage/ObservationCache.h"

namespace data_layer {

domain::FetchResult ObservationProvider::getObservations(const domain::Selection& selection) const{

    domain::FetchResult fr;
    for(auto year : selection.years){
        for(auto city : selection.cities){
            for(auto metric : selection.metrics){
                /*
                Passing pointers to the observations held in cache means the data must outlive
                the fetch result otherwise we have dangling pointers. fetch results should be destroyed after use
                */

                // check lookup for potentially returned nullptr
                const domain::Observation* observation = cache_.lookup(city, metric, year);

                if (observation != nullptr) {
                    fr.observations.push_back(observation);
                } else {
                    auto failures = cache_.lookupFailures(city, metric, year);

                    fr.failures.insert(
                        fr.failures.end(),
                        failures.begin(),
                        failures.end()
                    );
                }

            }
        }
    }
    return fr;
}

}