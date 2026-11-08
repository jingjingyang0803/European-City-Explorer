#pragma once

#include "domain/Catalogue.h"
#include "domain/Scoring.h"
#include "service_layer/provision/IObservationProvider.h"
#include "service_layer/scoring/ScoringService.h"

namespace service_layer {

class CityExplorerFacade {
public:
    // Both dependencies must outlive this facade. Ingestion must finish before
    // serving requests; the cache must not be modified while requests read it.
    CityExplorerFacade(const domain::Catalogue& catalogue,
                       const IObservationProvider& provider);

    const std::vector<domain::City>& cities() const;
    domain::ScoreResult computeScores(const domain::Priorities& priorities) const;

private:
    const domain::Catalogue& catalogue_;
    const IObservationProvider& provider_;
    ScoringService scoring_;
};

}
