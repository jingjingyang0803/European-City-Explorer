#pragma once

#include "data_layer/ingestion/IObservationWriter.h"
#include "data_layer/ingestion/adapter/ISourceAdapter.h"
#include <memory>

namespace data_layer {

class ObservationIngestor {
public:
    /**
     * @brief Construct a new Observation Ingestor
     * 
     * @param writer a reference to the writer created in main and passed to the constructor
     * @param sources the external api adapters created in main and held in a vector. Must be moved to hold unique ownership
     */
    ObservationIngestor::ObservationIngestor(IObservationWriter& writer, 
                                                        std::vector<std::unique_ptr<ISourceAdapter>> sources) 
                                                        : writer_(writer), adapters_(std::move(sources)){}

    /**
     * @brief call the adapters to fetch data from the external sources
     * 
     * @param selection the metrics and cities that we want called
     */
    void ingest(const domain::Selection& selection);

    /**
     * @brief Default destructor, the unique pointers will automatically destroy the adapters
     * 
     */
    ~ObservationIngestor() = default;
    
private:
    IObservationWriter& writer_;
    std::vector<std::unique_ptr<ISourceAdapter>> adapters_;
};

}