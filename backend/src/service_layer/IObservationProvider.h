#pragma once

#include "domain/Selection.h"
#include "domain/FetchResult.h"

/**
 * @brief 
 * 
 */
class IObservationProvider {
public:
    virtual FetchResult getObservations(const domain::Selection& selection) const = 0;
    virtual ~IObservationProvider() = default;
};