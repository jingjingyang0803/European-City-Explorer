#pragma once

#include "domain/Observation.h"
#include "domain/SourceFailure.h"
#include <vector>

namespace data_layer {

class IObservationWriter {
    public:  
    virtual ~IObservationWriter() = default;
      
    virtual void store(std::vector<domain::Observation> observations);
    virtual void recordFailures(std::vector<domain::SourceFailure> failures);
};

}