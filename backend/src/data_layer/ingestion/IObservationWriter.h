#pragma once

#include "domain/Observation.h"
#include "domain/SourceFailure.h"
#include <vector>

namespace data_layer {

class IObservationWriter {
    public:  
    virtual ~IObservationWriter() = default;
    
    virtual void store(std::vector<domain::Observation> obs) = 0;
    virtual void recordFailures(std::vector<domain::SourceFailure> fails) = 0;
};
}