#pragma once

#include "domain/Selection.h"
#include "domain/FetchResult.h"

/**
 * @brief 
 * 
 */
class IObservationProvider {
public:
    virtual domain::FetchResult getObservations(const domain::Selection& selection) const = 0;
    virtual ~IObservationProvider() = default;
};