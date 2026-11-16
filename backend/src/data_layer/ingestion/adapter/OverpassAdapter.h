#pragma once

#include "data_layer/ingestion/adapter/CurlClient.h"
#include "data_layer/ingestion/adapter/ISourceAdapter.h"
#include "domain/Catalogue.h"

#include <deque>
#include <string>
#include <mutex>
#include <vector>

namespace data_layer
{
    // This adapter fetches data from Overpass API, doing one HTTP POST request per city
    class OverpassAdapter : public ISourceAdapter
    {
    public:
        OverpassAdapter(const domain::Catalogue &catalogue, const CurlClient &client)
            : catalogue_(catalogue), client_(client) {}

        domain::Source source() const override { return domain::Source::Overpass; }

        domain::FetchResult fetch(const domain::Selection &selection) override;

    private:
        void fetchCity(const domain::City &city,
                       const std::vector<const domain::Metric *> &metrics,
                       const std::vector<domain::Year> &years,
                       domain::FetchResult &result,
                       std::mutex &resultMutex);

        const domain::Catalogue &catalogue_;
        const CurlClient &client_;
        std::deque<domain::Observation> storage_;
    };
}