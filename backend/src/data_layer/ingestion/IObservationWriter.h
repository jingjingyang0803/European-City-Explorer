#pragma once

#include "domain/Observation.h"
#include "domain/SourceFailure.h"
#include <vector>

namespace data_layer {

/**
 * @brief Interface providing virtual methods for writing data into the cache.
 * 
 */
class IObservationWriter {
public:  
    /**
     * @brief store a vector of observations in the cache.
     * 
     * @param observations the vector of observation objects to be stored
     */
    virtual void store(std::vector<domain::Observation> observations);
    /**
     * @brief stores the failure logs into the cache. These are metrics that were
     * not able to be obtained from the external sources.
     * 
     * @param failures vector of SourceFailure objects
     */
    virtual void recordFailures(std::vector<domain::SourceFailure> failures);

    virtual ~IObservationWriter() = default;
};

}