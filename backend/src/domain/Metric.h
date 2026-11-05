#pragma once

#include "domain/Ids.h"
#include "domain/Category.h"
#include "domain/Source.h"

#include <string>

namespace domain {

/**
 * @brief Defines a metric.
 * Category: which score it contributes to
 * name: Human readable description of metric
 * unit: the units of the metric's data
 * higherIsBetter: the metric should be maximized/minimized in calcs
 * source: which external source was it obtained from
 * sourceRef: exact reference to the source of the metric's data
 */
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
