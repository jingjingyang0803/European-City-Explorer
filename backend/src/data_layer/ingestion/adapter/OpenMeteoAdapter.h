#pragma once

#include "data_layer/ingestion/adapter/CurlClient.h"
#include "data_layer/ingestion/adapter/ISourceAdapter.h"
#include "domain/Catalogue.h"

#include <deque>
#include <string>
#include <vector>

namespace data_layer
{
    // The adapter fetches weather and air quality metrics from Open-Meteo API

    class OpenMeteoAdapter : public ISourceAdapter
    {
    public:
        OpenMeteoAdapter(const domain::Catalogue &catalogue, const CurlClient &client)
            : catalogue_(catalogue), client_(client) {}

        domain::Source source() const override { return domain::Source::OpenMeteo; }

        domain::FetchResult fetch(const domain::Selection &selection) override;

    private:
        void fetchCityYear(const domain::City &city,
                           domain::Year year,
                           const std::vector<const domain::Metric *> &weatherMetrics,
                           const std::vector<const domain::Metric *> &airMetrics,
                           domain::FetchResult &result);

        const domain::Catalogue &catalogue_;
        const CurlClient &client_;
        std::deque<domain::Observation> storage_;
    };
}