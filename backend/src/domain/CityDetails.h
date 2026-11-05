#pragma once
 
#include "domain/Catalogue.h"
#include "domain/Ids.h"
#include "domain/Observation.h"
#include "domain/FetchResult.h"
 
#include <vector>

namespace domain {

/**
 * @brief holds the observations and information related to them
 * for a given city, in a format appropriate for performing
 * scoring calculations
 * 
 */
struct CityDetails {
    City city;
    std::vector<Year> referenceYears; 
    std::vector<FetchResult> yearsData;
    std::vector<MetricId> missingMetrics;
};
}