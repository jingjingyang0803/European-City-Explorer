#pragma once
#include "domain/Source.h"
#include "domain/FetchResult.h"
#include "domain/Selection.h"

namespace data_layer {

/**
 * @brief Abstract class for creating external API adapters for different sources
 * 
 */
class ISourceAdapter {
public:
    /**
     * @brief Returns the source this adapter is responsible for.
     * @return domain::Source 
     */
    virtual domain::Source source() const = 0;
    /**
     * @brief fetch results from the external source. Overriden in the child classes,
     * provides unique metrics for each source.
     * 
     * @param selection The metrics, cities, and years to get data for
     * @return domain::FetchResult A vector of observations, 
     * and a vector of failures for metrics that couldnt be obtained
     */
    virtual domain::FetchResult fetch(const domain::Selection& selection) = 0;

    virtual ~ISourceAdapter() = default;
};
}