#pragma once

#include "data_layer/ingestion/adapter/CurlClient.h"
#include "data_layer/ingestion/adapter/ISourceAdapter.h"
#include "domain/Catalogue.h"

#include <deque>
#include <string>
#include <vector>

namespace data_layer
{
    // The adapter fetches institutional, academic publication, and citation metrics from OpenAlex API
    class OpenAlexAdapter : public ISourceAdapter
    {
    public:
        OpenAlexAdapter(const domain::Catalogue &catalogue, const CurlClient &client)
            : catalogue_(catalogue), client_(client) {}

        domain::Source source() const override { return domain::Source::OpenAlex; }

        domain::FetchResult fetch(const domain::Selection &selection) override;

    private:
        void fetchCity(const domain::City &city,
                       const std::vector<const domain::Metric *> &metrics,
                       const std::vector<domain::Year> &years,
                       domain::FetchResult &result);

        const domain::Catalogue &catalogue_;
        const CurlClient &client_;
        std::deque<domain::Observation> storage_;
    };
}