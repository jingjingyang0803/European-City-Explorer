#pragma once

#include "domain/Ids.h"

#include <string>

namespace domain {

struct Metric {
    MetricId id{};
    Category category{};
    std::string name;
    std::string unit;
    bool higherIsBetter{};
    std::string source;
};
}
