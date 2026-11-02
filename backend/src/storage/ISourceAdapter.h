#pragma once
#include "domain/Source.h"
#include "domain/FetchResult.h"
#include "domain/Selection.h"

namespace storage {

class ISourceAdapter {
public:
    /**
     * @brief 
     * 
     * @return domain::Source 
     */
    virtual domain::Source source() const = 0;
    virtual domain::FetchResult fetch(const domain::Selection& selection) = 0;
};

}