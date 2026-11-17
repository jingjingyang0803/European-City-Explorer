#pragma once

#include "data_layer/ingestion/adapter/ISourceAdapter.h"
#include "data_layer/ingestion/adapter/CurlClient.h"
#include "domain/Catalogue.h"

#include <map>
#include <string>
#include <utility>
#include <vector>
#include <deque>

namespace data_layer
{

    /**
     * @brief Fetches country-level indicator data from the World Bank API (one request per metric).
     * @note FetchResults hold pointers to internal storage and must be copied before the next fetch() call.
     */
    class WorldBankAdapter : public ISourceAdapter
    {
    public:
        /**
         * @brief Constructs a WorldBankAdapter.
         * @param catalogue Domain catalogue with city country codes and metrics.
         * @param client HTTP client for API requests.
         */
        WorldBankAdapter(const domain::Catalogue &catalogue, const CurlClient &client)
            : catalogue_(catalogue), client_(client) {}

        /**
         * @brief Returns the source identifier.
         * @return domain::Source::WorldBank
         */
        domain::Source source() const override { return domain::Source::WorldBank; }

        /**
         * @brief Fetches World Bank observations for the given selection.
         * @param selection Selected cities, metrics, and years.
         * @return Fetched observations and failures.
         */
        domain::FetchResult fetch(const domain::Selection &selection) override;

        // map: <(country code, year), value)> (null values are omitted)
        using ValueMap = std::map<std::pair<std::string, int>, double>;

        /**
         * @brief Parses a World Bank JSON response into a (country code, year) -> value map.
         * @param body Raw JSON response body.
         * @return Map of parsed values, omitting nulls.
         */
        static ValueMap parseResponse(const std::string &body);

    private:
        /**
         * @brief Fetches a single indicator across all requested countries and years.
         * @param metric Target metric.
         * @param cities Target cities.
         * @param years Target years.
         * @param result Output struct for observations and failures.
         */
        void fetchMetric(
            const domain::Metric &metric,
            const std::vector<const domain::City *> &cities,
            const std::vector<domain::Year> &years,
            domain::FetchResult &result);

        const domain::Catalogue &catalogue_;
        const CurlClient &client_;

        // this uses std::deque and not vector because the push_back is used in the implementation
        // of this adapter and push_back never invalidates references to existing elements.
        // Therefore pointers handed out in FetchResult stay valid while the storage grows.
        // Calling push_back on a vector could lead to a re-allocation and therefore dangling pointers.
        // The storage is cleared on ever fetch() call, so callers must copy observations before the next call.
        std::deque<domain::Observation> storage_;
    };

}