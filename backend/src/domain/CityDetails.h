#pragma once
 
#include "domain/Catalogue.h"
#include "domain/Ids.h"
#include "domain/Observation.h"
 
#include <vector>

namespace domain {

struct CityDetails {
    City city;
    std::vector<Year> referenceYears; 
    std::vector<FetchResult> yearsData;
    std::vector<MetricId> missingMetrics;
};
}