#pragma once

#include "domain/Metric.h"
#include "domain/Observation.h"
#include "domain/Scoring.h"

#include <vector>

namespace service_layer {

class ScoringService {
public:
    // cityIds defines both the output order and the normalization population.
    // For each city/metric, use its latest finite observation from the input.
    domain::ScoreResult score(
        const std::vector<const domain::Observation*>& observations,
        const std::vector<domain::Metric>& metrics,
        const domain::Priorities& priorities,
        const std::vector<domain::CityId>& cityIds) const;
};

}
