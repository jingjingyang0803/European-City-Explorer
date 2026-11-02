#pragma once

#include "domain/Ids.h"
#include "domain/Source.h"

#include <string>

namespace domain {
    
enum class FailureReason{
    NotFound    = 1,
    Timeout     = 2,
    ParseError  = 3,
    HttpError   = 4,
};

/*
Right now it shows failure on a metric by metric case for each city and each year. 
Do we need this level of resolution in the failure report?
*/ 
struct SourceFailure {
    Source              source;
    domain::CityId      city;
    domain::MetricId    metric;
    domain::Year        year;
    FailureReason       reason;    
    std::string         detail;     
};
}