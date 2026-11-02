#pragma once

#include "domain/Ids.h"
#include "domain/City.h"
#include "domain/Metric.h"

#include <vector>

namespace domain {

struct Selection {
    std::vector<CityId> cities;
    std::vector<MetricId> metrics;
    std::vector<Year> years;
};
}