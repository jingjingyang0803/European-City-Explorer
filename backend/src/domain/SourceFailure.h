#pragma once

#include "domain/Ids.h"
#include "domain/Source.h"

#include <string>

namespace domain {
    
/**
 * @brief Reasons for a metric to fail to be retrieved from a source
 */
enum class FailureReason{
    NotFound    = 1,
    Timeout     = 2,
    ParseError  = 3,
    HttpError   = 4,
};

/**
 * @brief A failed metric
 * soource: the source it was attempted from
 * cityId: the city for which the metric was attempted
 * metricId: the metric that was attempted
 * year: the year for which the metric was attempted
 * reason: the reason for failure
 * detail: a message describing the reason for failure
 */
struct SourceFailure {
    Source          source;
    CityId          city;
    MetricId        metric;
    Year            year;
    FailureReason   reason;    
    std::string     detail;     
};
}