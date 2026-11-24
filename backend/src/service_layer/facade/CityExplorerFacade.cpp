#include "service_layer/facade/CityExplorerFacade.h"

namespace service_layer {

CityExplorerFacade::CityExplorerFacade(const domain::Catalogue& catalogue,
                                     const IObservationProvider& provider)
    : catalogue_(catalogue), provider_(provider) {}

const std::vector<domain::City>& CityExplorerFacade::cities() const {
    return catalogue_.cities;
}

domain::ScoreResult CityExplorerFacade::computeScores(
    const domain::Priorities& priorities) const {
    // Normalize over the whole catalogue, keeping scores stable when the UI
    // filters cities. Allowed years come from the existing getFullSelection().
    const auto selection = domain::getFullSelection(catalogue_);
    const auto fetched = provider_.getObservations(selection);

    auto result = scoring_.score(fetched.observations, catalogue_.metrics,
                          priorities, selection.cities);
    result.failures = fetched.failures;

    result.totalSuccessfulFetches = fetched.observations.size();
    result.totalFailures = fetched.failures.size();

    return result;
}

}
