#include "ObservationCache.h"

namespace data_layer {


const domain::Observation* ObservationCache::lookup( domain::CityId city_id, 
                                                            domain::MetricId metric_id, 
                                                            domain::Year year) const
{
    //avoid copying the observations, return a const pointer to it
    const domain::Observation* op = &data_.at(year).at(city_id).at(metric_id);
    return op;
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