#pragma once

#include "storage/IObservationWriter.h"
#include "storage/ISourceAdapter.h"
#include <memory>

namespace data_layer {

class ObservationIngestor {
    public:
    
    ObservationIngestor() = default;
    ~ObservationIngestor() = default;
    
    private:
    IObservationWriter& writer_;
    std::vector<std::unique_ptr<ISourceAdapter>>adapters_;
};

}