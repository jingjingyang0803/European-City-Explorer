#pragma once
 
#include "data_layer/ingestion/adapter/CurlClient.h"
#include "data_layer/ingestion/adapter/ISourceAdapter.h"
#include "domain/Catalogue.h"
 
#include <map>
#include <string>
#include <utility>
#include <vector>
#include <deque>
 
namespace data_layer {
 
/* - adapter: fetches data from Eurostat API (one request per metric; all cities at once)
 * - Metric::sourceRef has the form "<dataset>?<dim>=<value>&<dim>=<value>"
 * - City dimensions per dataset family:
 *      - "urb_*" (urban audit):  dimension "cities", code City::eurostatCode
 *      - everything else: dimension "geo", code "<first 2 letters of eurostatCode>_CAP
 * - note: FetchResults hold pointers to the aadapter's internal storage; they need to be copied before the next fetch call
 */ 
class EurostatAdapter : public ISourceAdapter {
public:
    EurostatAdapter(const domain::Catalogue& catalogue, const CurlClient& client)
        : catalogue_(catalogue), client_(client) {}
 
    domain::Source source() const override { return domain::Source::Eurostat; }

    domain::FetchResult fetch(const domain::Selection& selection) override;
 
    // map: <(country code, year), value)> (null values are omitted).
    using ValueMap = std::map<std::pair<std::string, int>, double>;
 
    static ValueMap parseResponse(const std::string& body, const std::string& geoDimension);
 
private:
    void fetchMetric(
        const domain::Metric& metric,
        const std::vector<const domain::City*>& cities,
        const std::vector<domain::Year>& years,
        domain::FetchResult& result);
 
    const domain::Catalogue& catalogue_;
    const CurlClient& client_;

    // this uses std::deque and not vector because the push_back is used in the implementation
    // of this adapter and push_back never invalidates references to existing elements.
    // Therefore pointers handed out in FetchResult stay valid while the storage grows.
    // Calling push_back on a vector could lead to a re-allocation and therefore dangling pointers.
    // The storage is cleared on ever fetch() call, so callers must copy observations before the next call.
    std::deque<domain::Observation> storage_; 
};
 
}