#pragma once

#include "domain/Observation.h"
#include "domain/SourceFailure.h"
#include <vector>

class IObservationWriter {
public:  
    virtual void store(std::vector<domain::Observation> obs);
    virtual void recordFailures(std::vector<domain::SourceFailure> fails);
};