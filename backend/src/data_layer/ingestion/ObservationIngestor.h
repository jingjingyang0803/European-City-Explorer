#pragma once

namespace data_layer {

class ObservationIngestor {
    public:
    
    ObservationIngestor() = default;
    ~ObservationIngestor() = default;
    
    private:
    IObservationWriter& writer_;
    std::vector<unique_ptr<ISourceAdapter>>adapters_;
};
}