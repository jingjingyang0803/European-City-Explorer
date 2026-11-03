#include "ObservationIngestor.h"
#include <vector>
#include <memory>

namespace storage{

void ObservationIngestor::ingest(const domain::Selection& selection){

    //TODO: Discuss input params to adapters. each one has a sublist of metrics unique to it
    //TODO: Suggest we add a field in selection for the adapter, and call ingest once for each 
    for(auto &adapter : adapters_){
        
    }
}

}