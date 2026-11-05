#include "ObservationCache.h"

namespace data_layer {


const domain::Observation* ObservationCache::lookup( domain::CityId city_id, 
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

void ObservationCache::store(std::vector<domain::Observation> observations){
    for(auto obs : observations){
        data_[obs.year][obs.cityId][obs.metricId] = obs;
    }
}

//TODO: decide specifically how the failures are needed. right now there is no categorization by City, Metric etc
void ObservationCache::recordFailures(std::vector<domain::SourceFailure> failures){
    for(auto fail : failures){
        failures_.push_back(fail);
    }
}


}