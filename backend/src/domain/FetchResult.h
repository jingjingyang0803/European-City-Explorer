#pragma once

#include "domain/Observation.h"
#include "domain/SourceFailure.h"

#include <vector>

namespace domain {

/**
 * @brief contains pointers to const observations retrieved from the
 * cache, as to avoid unnessesary copies. Also contains failure 
 * information for the metrics that were not obtained.
 * 
 */
struct FetchResult {
    std::vector<const domain::Observation*> observations;
    std::vector<domain::SourceFailure> failures;
};
}