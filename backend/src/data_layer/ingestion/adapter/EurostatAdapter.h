#pragma once

#include "data_layer/ingestion/adapter/CurlClient.h"
#include "data_layer/ingestion/adapter/ISourceAdapter.h"
#include "domain/Catalogue.h"

#include <map>
#include <string>
#include <utility>
#include <vector>
#include <deque>

namespace data_layer
{

    /**
     * @brief Fetches statistical data from the Eurostat API (one request per metric across all cities).
     *
     * Metric::sourceRef has the form "<dataset>?<dim>=<value>&<dim>=<value>".
     * City dimension is "cities" (City::eurostatCode) for "urb_*" datasets, or "geo" ("<country>_CAP") otherwise.
     * @note FetchResults hold pointers to internal storage and must be copied before the next fetch() call.
     */
    class EurostatAdapter : public ISourceAdapter
    {
    public:
        /**
         * @brief Constructs a EurostatAdapter.
         * @param catalogue Domain catalogue with city Eurostat codes and metrics.
         * @param client HTTP client for API requests.
         */
        EurostatAdapter(const domain::Catalogue &catalogue, const CurlClient &client)
            : catalogue_(catalogue), client_(client) {}

        /**
         * @brief Returns the source identifier.
         * @return domain::Source::Eurostat
         */
        domain::Source source() const override { return domain::Source::Eurostat; }

        /**
         * @brief Fetches Eurostat observations for the given selection.
         * @param selection Selected cities, metrics, and years.
         * @return Fetched observations and failures.
         */
        domain::FetchResult fetch(const domain::Selection &selection) override;

        // map: <(country code, year), value)> (null values are omitted).
        using ValueMap = std::map<std::pair<std::string, int>, double>;

        /**
         * @brief Parses a Eurostat JSON-stat response into a (geo code, year) -> value map.
         * @param body Raw JSON response body.
         * @param geoDimension Geographical dimension name ("cities" or "geo").
         * @return Map of parsed values, omitting nulls.
         */
        static ValueMap parseResponse(const std::string &body, const std::string &geoDimension);

    private:
        /**
         * @brief Fetches a single Eurostat metric across all requested cities and years.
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