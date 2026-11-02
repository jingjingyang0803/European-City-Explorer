#pragma once
#include "domain/Source.h"
#include "domain/FetchResult.h"
#include "domain/Selection.h"

namespace data_layer {

class ISourceAdapter {
    public:
    virtual ~ISourceAdapter() = default;
    
    /**
     * @brief 
     * 
     * @return domain::Source 
     */
    virtual domain::Source source() const = 0;
    virtual domain::FetchResult fetch(const domain::Selection& selection) = 0;
};
}