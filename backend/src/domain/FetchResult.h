#pragma once

#include "domain/Observation.h"
#include "domain/SourceFailure.h"
#include <vector>


struct FetchResult {
    std::vector<const domain::Observation*> observations;
    std::vector<domain::SourceFailure> failures;
};