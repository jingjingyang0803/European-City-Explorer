#pragma once
 
#include "domain/Ids.h"
 
#include <string>
#include <vector>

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

/**
 * @brief A failed metric, provides the source it was attempted from    
 * and a message describing the reason for failure
 * 
 */
struct SourceFailure {
    std::string source;
    std::string message;
};
/**
 * @brief the return for a Selection (metric data) request. 
 * Contains the realised metrics (Observations) and logs of failed metrics (SourceFailures)
 */
struct FetchResult {
    std::vector<Observation> observations;
    std::vector<SourceFailure> failures;
};
}