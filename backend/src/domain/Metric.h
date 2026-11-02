#pragma once

#include "domain/Ids.h"
#include "domain/Category.h"
#include "domain/Source.h"

#include <string>

namespace domain {

struct Metric {
    MetricId id{};
    Category category{};
    std::string name;
    std::string unit;
    bool higherIsBetter{};
    Source source;
    std::string sourceRef;
};
}
