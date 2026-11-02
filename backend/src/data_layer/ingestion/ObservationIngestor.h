#pragma once

#include "data_layer/ingestion/IObservationWriter.h"
#include "data_layer/ingestion/adapter/ISourceAdapter.h"
#include <memory>

namespace data_layer {

class ObservationIngestor {
    public:
    
    ObservationIngestor() = default;
    ~ObservationIngestor() = default;
    
    private:
    IObservationWriter& writer_;
    std::vector<std::unique_ptr<ISourceAdapter>> adapters_;
};

}