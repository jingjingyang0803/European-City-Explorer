#pragma once

#include "service_layer/provision/IObservationProvider.h"

namespace domain { class Selection; }

namespace data_layer {

class ObservationCache;

/**
 * @brief Serves observations from an ObservationCache. The cache must
 *        outlive this provider. Called from the Service layer Facade when it needs observations
 */
class ObservationProvider : public IObservationProvider {
public:
    /**
     * @brief Construct a new Observation Provider object, declared explicit to avoid implicit conversion
     * 
     * @param cache A reference to the cache where the data is stored
     */
    explicit ObservationProvider(const ObservationCache& cache) : cache_(cache) {}

    /**
     * @brief Get a set of observations from the cache
     * 
     * @param selection the Selection object containing the cities, metrics, and years desired
     * @return FetchResult A vector of the Observations that were found, and a list of failures 
     * of metrics that dont exist in the cache
     */
    domain::FetchResult getObservations(const domain::Selection& selection) const override;

private:
    const ObservationCache& cache_; 
};

}