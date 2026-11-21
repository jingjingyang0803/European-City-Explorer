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
     * @brief Fetches institution, publication, and citation metrics from the OpenAlex API.
     */
    class OpenAlexAdapter : public ISourceAdapter
    {
    public:
        /**
         * @brief Constructs an OpenAlexAdapter.
         * @param catalogue Domain catalogue with city names and metrics.
         * @param client HTTP client for API requests.
         */
        OpenAlexAdapter(const domain::Catalogue &catalogue, const CurlClient &client)
            : catalogue_(catalogue), client_(client) {}

        /**
         * @brief Returns the source identifier.
         * @return domain::Source::OpenAlex
         */
        domain::Source source() const override { return domain::Source::OpenAlex; }

        /**
         * @brief Fetches OpenAlex observations for the given selection.
         * @param selection Selected cities, metrics, and years.
         * @return Fetched observations and failures.
         */
        domain::FetchResult fetch(const domain::Selection &selection) override;

    private:
        /**
         * @brief Queries OpenAlex for all institutions in a single city.
         * @param city Target city.
         * @param metrics Metrics to extract (institutions, works, citations).
         * @param years Years to replicate the totals across.
         * @param result Output struct for observations and failures.
         * @param resultMutex Mutex protecting concurrent writes to result and storage_.
         */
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