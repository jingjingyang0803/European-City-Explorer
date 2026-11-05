#pragma once
 
#include "domain/Ids.h" 

namespace domain {

/**
 * @brief A realised metric, tied to its metricID, CityID, and year
 * 
 */
struct Observation {
    CityId cityId{};
    MetricId metricId{};
    Year year{};
    double value{};
};
}