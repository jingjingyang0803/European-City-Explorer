#pragma once

#include "domain/Selection.h"
#include "domain/FetchResult.h"

/**
 * @brief Interface to request Observation data from the storage layer
 * 
 */
class IObservationProvider {
public:
    /**
     * @brief Get the Observations object from the cache
     * 
     * @param selection Selection objects contain the set of years, cities, metrics for which
     * data is being requested
     * @return FetchResult The Observations, and failures of all data requested
     */
    virtual domain::FetchResult getObservations(const domain::Selection& selection) const = 0;
    virtual ~IObservationProvider() = default;
};