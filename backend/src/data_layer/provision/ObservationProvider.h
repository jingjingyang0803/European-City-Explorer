#pragma once

#include "service_layer/provision/IObservationProvider.h"

namespace domain { class Selection; }

namespace data_layer {

class ObservationCache;

/**
 * @brief Serves observations from an ObservationCache. The cache must
 *        outlive this provider.
 */
class ObservationProvider : public IObservationProvider {
public:
    explicit ObservationProvider(const ObservationCache& cache) : cache_(cache) {}
    domain::FetchResult getObservations(const domain::Selection& selection) const override;

private:
    const ObservationCache& cache_; 
};

}