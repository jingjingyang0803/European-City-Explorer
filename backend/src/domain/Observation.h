#pragma once
 
#include "domain/Ids.h" 

namespace domain {

struct Observation {
    CityId cityId{};
    MetricId metricId{};
    Year year{};
    double value{};
};
}