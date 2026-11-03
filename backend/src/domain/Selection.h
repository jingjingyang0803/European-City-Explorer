#pragma once

#include "domain/Ids.h"
#include "domain/City.h"
#include "domain/Metric.h"

#include <vector>

namespace domain {

/**
 * @brief Object containing the cities, metric, years for
 * which data is desired
 */
struct Selection {
    std::vector<CityId> cities;
    std::vector<MetricId> metrics;
    std::vector<Year> years;
};
}