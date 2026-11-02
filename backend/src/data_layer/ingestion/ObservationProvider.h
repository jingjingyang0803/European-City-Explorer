#pragma once

#include "services/IObservationProvider.h"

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
    FetchResult getObservations(const domain::Selection& selection) const override;

private:
    const ObservationCache& cache_; 
};

}