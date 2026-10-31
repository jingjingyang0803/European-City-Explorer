#pragma once
 
#include "domain/Ids.h"
 
#include <string>
#include <vector>

namespace domain {

struct Observation {
    CityId cityId{};
    MetricId metricId{};
    Year year{};
    double value{};
};

struct SourceFailure {
    std::string source;
    std::string message;
};

struct FetchResult {
    std::vector<Observation> observations;
    std::vector<SourceFailure> failures;
};
}