#include "service_layer/scoring/ScoringService.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>
#include <stdexcept>
#include <utility>

namespace service_layer {

domain::ScoreResult ScoringService::score(
    const std::vector<const domain::Observation*>& observations,
    const std::vector<domain::Metric>& metrics,
    const domain::Priorities& priorities,
    const std::vector<domain::CityId>& cityIds) const {
    
    // Validate input categories are in range
    for (const auto& entry : priorities.weights) {
        if (entry.second < 1 || entry.second > 5) {
            throw std::invalid_argument("Category weights must be between 1 and 5");
        }
    }

    // Validate input cities for duplicates
    const std::set<domain::CityId> selectedCities(cityIds.begin(), cityIds.end());
    if (selectedCities.size() != cityIds.size()) {
        throw std::invalid_argument("Duplicate city ID");
    }

    // Validate input metrics for duplicates
    std::map<domain::MetricId, const domain::Metric*> definitions;
    for (const auto& metric : metrics) {
        if (!definitions.emplace(metric.id, &metric).second) {
            throw std::invalid_argument("Duplicate metric ID");
        }
    }

    // Keep pointers only during this call; the cache continues to own the data.
    using Key = std::pair<domain::CityId, domain::MetricId>;
    std::map<Key, const domain::Observation*> latest;
    
    // Validate observation value
    for (const auto* observation : observations) {
        // Guard against null pointers or invalid numbers
        if (observation == nullptr || !std::isfinite(observation->value)) {
            continue;
        }

        // Guard against cities or metrics that aren't allowed/defined
        if ((selectedCities.count(observation->cityId) == 0) || (definitions.count(observation->metricId) == 0)) {
            continue;
        }

        // Valid observation: continue processing 
        const Key key{observation->cityId, observation->metricId};
        const auto found = latest.find(key);

        if (found == latest.end() || observation->year > found->second->year) {
            latest[key] = observation;
        } 
        else if(observation->year == found->second->year && observation->value != found->second->value) {
            throw std::invalid_argument("Conflicting observations for the same city, metric and year");
        }
    }

    // Accumulate normalized metric scores by city and category.
    struct Average { double sum = 0; unsigned count = 0; };
    std::map<domain::CityId, std::map<Category, Average>> categories;

    for (const auto& metric : metrics) {
        std::vector<const domain::Observation*> available;
        
        for (const auto &cityId : cityIds) {
            const auto found = latest.find({cityId, metric.id});
            if (found != latest.end()) available.push_back(found->second);
        }
        if (available.empty()) continue;

        double minimum = available.front()->value;
        double maximum = minimum;
        for (const auto* observation : available) {
            minimum = std::min(minimum, observation->value);
            maximum = std::max(maximum, observation->value);
        }
        for (const auto* observation : available) {
            double normalized = 50.0;
            if (maximum != minimum) {
                // Scale first to avoid overflow for finite values near DBL_MAX.
                const double scale = std::max(std::abs(minimum), std::abs(maximum));
                const double low = minimum / scale;
                const double high = maximum / scale;
                const double value = observation->value / scale;
                const double fraction = metric.higherIsBetter
                    ? (value - low) / (high - low)
                    : (high - value) / (high - low);
                normalized = 100.0 * std::clamp(fraction, 0.0, 1.0);
            }
            auto& average = categories[observation->cityId][metric.category];
            average.sum += normalized;
            ++average.count;
        }
    }

    domain::ScoreResult result;
    for (const auto cityId : cityIds) {
        domain::CityScore city;
        city.cityId = cityId;
        double weighted = 0.0;
        double totalWeight = 0.0;
        const auto found = categories.find(cityId);
        if (found != categories.end()) {
            for (const auto& entry : found->second) {
                const double value = entry.second.sum / entry.second.count;
                city.categoryScores.emplace(entry.first, value);
                const auto weight = priorities.weights.find(entry.first);
                const int w = weight == priorities.weights.end() ? 3 : weight->second;
                weighted += value * w;
                totalWeight += w;
            }
        }
        // No usable observations: empty categories and nullopt, never a fake zero.
        if (totalWeight > 0.0) city.overallScore = weighted / totalWeight;
        result.scores.push_back(std::move(city));
    }
    return result;
}

}
