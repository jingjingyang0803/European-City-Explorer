#pragma once

#include "domain/Observation.h"
#include "domain/SourceFailure.h"

#include <vector>

namespace domain {

struct FetchResult {
    std::vector<domain::Observation> observations;
    std::vector<domain::SourceFailure> failures;
};
}