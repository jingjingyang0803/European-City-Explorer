#include "ObservationCache.h"
#include <utility>

namespace data_layer {


const domain::Observation* ObservationCache::lookup(domain::CityId city_id, 
                                                            domain::MetricId metric_id, 
                                                            domain::Year year) const
{
    // avoid copying the observations, return a const pointer to it.
    // This uses find() instead of at() to prevent std::out_of_range being thrown.
    // Still, nullptr is returned for mising entries

    // find the requested year
    const auto yearIterator = data_.find(year);
    if (yearIterator == data_.end()) {
        return nullptr;
    }

    // find the requested city within the year
    const auto cityIterator = yearIterator->second.find(city_id);
    if (cityIterator == yearIterator->second.end()) {
        return nullptr;
    }

    // find the requested metric within the city
    const auto metricIterator = cityIterator->second.find(metric_id);
    if (metricIterator == cityIterator->second.end()) {
        return nullptr;
    }

    // return a pointer to the observation stored
    return &metricIterator->second;
}

const domain::SourceFailure* ObservationCache::getFailure( domain::CityId city_id, 
                                                            domain::MetricId metric_id, 
                                                            domain::Year year) const
{
    // avoid copying the observations, return a const pointer to it.
    // This uses find() instead of at() to prevent std::out_of_range being thrown.
    // Still, nullptr is returned for mising entries
    
    // find the requested year
    const auto yearIterator = failures_.find(year);
    if (yearIterator == failures_.end()) {
        return nullptr;
    }

    // find the requested city within the year
    const auto cityIterator = yearIterator->second.find(city_id);
    if (cityIterator == yearIterator->second.end()) {
        return nullptr;
    }

    // find the requested metric within the city
    const auto metricIterator = cityIterator->second.find(metric_id);
    if (metricIterator == cityIterator->second.end()) {
        return nullptr;
    }

    // return a pointer to the FailureReason stored
    return &metricIterator->second;
}

void ObservationCache::store(std::vector<domain::Observation> observations){
    for(auto& obs : observations){
        data_[obs.year][obs.cityId][obs.metricId] = obs;
    }
}


void ObservationCache::recordFailures(std::vector<domain::SourceFailure> failures){
    for(auto& fail : failures){
        failures_[fail.year][fail.city][fail.metric] = fail;
    }
}

std::vector<domain::SourceFailure> ObservationCache::lookupFailures(
    domain::CityId city_id,
    domain::MetricId metric_id,
    domain::Year year
) const {
    const auto yearIt = failures_.find(year);
    if (yearIt == failures_.end()) return {};

    const auto cityIt = yearIt->second.find(city_id);
    if (cityIt == yearIt->second.end()) return {};

    const auto metricIt = cityIt->second.find(metric_id);
    if (metricIt == cityIt->second.end()) return {};

    return metricIt->second;
}

}