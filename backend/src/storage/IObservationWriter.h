#pragma once

#include "domain/Observation.h"
#include "domain/SourceFailure.h"
#include <vector>

namespace storage {

class IObservationWriter {
public:  
    virtual void store(std::vector<domain::Observation> observations);
    virtual void recordFailures(std::vector<domain::SourceFailure> failures);
};

}