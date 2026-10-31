#pragma once

#include "domain/Ids.h"
#include "domain/City.h"
#include "domain/Metric.h"

#include <vector>

namespace domain {

struct Selection {
    std::vector<City> cities;
    std::vector<Metric> metrics;
    std::vector<Year> years;
};
}