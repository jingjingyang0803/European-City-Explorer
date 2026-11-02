#pragma once

#include "domain/Ids.h"
#include "domain/City.h"
#include "domain/Metric.h"
#include "domain/Selection.h"
#include "domain/Observation.h"
#include "domain/SourceFailure.h"
#include "IObservationWriter.h"

#include <map>
#include <vector>

namespace data_layer {

class ObservationCache : public IObservationWriter{
    public:
    ObservationCache() = default;
    
    // Non-copyable (copies would be expensive and could drift apart), but movable.
    ObservationCache(const ObservationCache&) = delete;
    ObservationCache& operator=(const ObservationCache&) = delete;
    ObservationCache(ObservationCache&&) = default;
    ObservationCache& operator=(ObservationCache&&) = default;
    
    /**
     * @brief Finds cached observations for one city, metric and year.
     *
     * @param city_id   City to look up.
     * @param metric_id Metric to look up.
     * @param year      Year to look up.
     * @return Pointer to the stored observations, or nullptr if none are cached.
     *         The pointer is invalidated by a later call to store().
     */
    const domain::Observation* lookup(domain::CityId city_id, domain::MetricId metric_id, domain::Year year) const;

    /**
     * @brief Adds observations to the cache, taking ownership of them.
     *
     * @param obs Observations to store; moved from.
     */
    void store(std::vector<domain::Observation> observations) override;

    /**
     * @brief Stores if a source failed to provide a metric for each city and year
     * 
     * @param failures 
     */
    void recordFailures(std::vector<domain::SourceFailure> failures) override;
    
    
    ~ObservationCache() = default;
    private:
    std::vector<domain::SourceFailure> failures_;
    
    std::map<domain::Year,
             std::map<domain::CityId,
                      std::map<domain::MetricId,
                               domain::Observation>>> data_;
};

}