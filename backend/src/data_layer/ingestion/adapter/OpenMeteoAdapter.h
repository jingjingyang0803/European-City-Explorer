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
    /**
     * @brief Fetches historical weather and air quality metrics from the Open-Meteo API.
     */
    class OpenMeteoAdapter : public ISourceAdapter
    {
    public:
        /**
         * @brief Constructs an OpenMeteoAdapter.
         * @param catalogue Domain catalogue with city coordinates and metrics.
         * @param client HTTP client for API requests.
         */
        OpenMeteoAdapter(const domain::Catalogue &catalogue, const CurlClient &client)
            : catalogue_(catalogue), client_(client) {}

        /**
         * @brief Returns the source identifier.
         * @return domain::Source::OpenMeteo
         */
        domain::Source source() const override { return domain::Source::OpenMeteo; }

        /**
         * @brief Fetches Open-Meteo observations for the given selection.
         * @param selection Selected cities, metrics, and years.
         * @return Fetched observations and failures.
         */
        domain::FetchResult fetch(const domain::Selection &selection) override;

    private:
        /**
         * @brief Fetches daily weather and hourly air quality data for one city.
         * @param city Target city.
         * @param years Target years.
         * @param weatherMetrics Daily weather metrics to query.
         * @param airMetrics Hourly air quality metrics (PM2.5) to query.
         * @param result Output struct for observations and failures.
         * @param resultMutex Mutex protecting concurrent writes to result and storage_.
         */
        void fetchCity(const domain::City &city,
                           const std::vector<domain::Year> &years,
                           const std::vector<const domain::Metric *> &weatherMetrics,
                           const std::vector<const domain::Metric *> &airMetrics,
                           domain::FetchResult &result,
                           std::mutex &resultMutex);

        const domain::Catalogue &catalogue_;
        const CurlClient &client_;
        std::deque<domain::Observation> storage_;
    };
}