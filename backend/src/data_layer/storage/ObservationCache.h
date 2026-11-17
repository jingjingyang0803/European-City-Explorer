#pragma once

#include "domain/Ids.h"
#include "domain/Observation.h"
#include "domain/SourceFailure.h"
#include "data_layer/ingestion/IObservationWriter.h"

#include <map>
#include <vector>

namespace data_layer {

/**
 * @brief Holds the data that was retrieved from the external sources. Data organized by
 * Year, City, Metric and containing Observation objects. Additionally keeps a vector record of
 * metrics that could not be obtained.
 *
 */
class ObservationCache : public IObservationWriter{
    public:
    ObservationCache() = default;

    // Non-copyable (copies would be expensive)
    ObservationCache(const ObservationCache&) = delete;
    ObservationCache& operator=(const ObservationCache&) = delete;
    // Movable (transfer ownership)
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
     * @brief gets the reason for an observation not being present
     * 
     * @param city_id   City to look up.
     * @param metric_id Metric to look up.
     * @param year      Year to look up.
     * 
     * @return Pointer to the FailureReason
     */
    const domain::SourceFailure* getFailure(domain::CityId city_id, domain::MetricId metric_id, domain::Year year) const;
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

    std::vector<domain::SourceFailure> lookupFailures(
        domain::CityId city_id,
        domain::MetricId metric_id,
        domain::Year year
    ) const;

    /**
     * @brief Default destructor, container objects automatically destroyed
     *
     */
    ~ObservationCache() noexcept override = default;
private:
    std::map<domain::Year,
             std::map<domain::CityId,
                      std::map<domain::MetricId,
                               domain::SourceFailure>>> failures_;
    
    std::map<domain::Year,
             std::map<domain::CityId,
                      std::map<domain::MetricId,
                               domain::Observation>>> data_;
};

}