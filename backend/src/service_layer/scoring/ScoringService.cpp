#include "service_layer/scoring/ScoringService.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>
#include <stdexcept>
#include <utility>

namespace service_layer {

struct Average { 
    double sum = 0; 
    unsigned count = 0; 
    unsigned interpolatedCount = 0; // Tracks metrics derived from trend extrapolation
};

// Streamlined context to keep helper parameters clean
struct EvaluationContext {
    using Key = std::pair<domain::CityId, domain::MetricId>;
    const std::vector<domain::Metric>& metrics;
    const std::vector<domain::CityId>& cityIds;
    const std::map<Key, const domain::Observation*>& latest;
    const std::set<Key>& interpolatedKeys;
};

/**
 * @brief Extrapolates missing 2026 observation values for each city and metric time series.
 * 
 * Groups observations by city and metric, sorts them chronologically by year, and uses 
 * the two most recent historical data points to calculate a linear slope to project 
 * the 2026 value. Skips extrapolation if 2026 data is already present or if there are 
 * fewer than 2 historical data points available to establish a slope.
 * 
 * @param observations A vector of valid observations across all cities and metrics.
 * @return std::vector<domain::Observation> A vector containing ONLY the newly generated 2026 projected observations.
 */
static std::vector<domain::Observation> interpolate(std::vector<domain::Observation> observations) {
    using SeriesKey = std::pair<domain::CityId, domain::MetricId>;
    std::map<SeriesKey, std::vector<domain::Observation>> timeSeriesMap;

    for (const auto& obs : observations) {
        if (!std::isfinite(obs.value)) {
            continue;
        }
        timeSeriesMap[{obs.cityId, obs.metricId}].push_back(obs);
    }

    constexpr domain::Year targetYear = domain::Year::Y2026;
    std::vector<domain::Observation> interpolatedObservations;

    for (auto& [key, series] : timeSeriesMap) {
        std::sort(series.begin(), series.end(), [](const auto& a, const auto& b) {
            return static_cast<int>(a.year) < static_cast<int>(b.year);
        });

        const bool hasTargetYear = std::any_of(series.begin(), series.end(), [targetYear](const auto& obs) {
            return static_cast<int>(obs.year) == static_cast<int>(targetYear);
        });

        if (hasTargetYear || series.size() < 2) {
            continue; 
        }

        const auto& p1 = series[series.size() - 2];
        const auto& p2 = series[series.size() - 1];

        const int yearDiff = static_cast<int>(p2.year) - static_cast<int>(p1.year);
        if (yearDiff == 0) {
            continue;
        }

        const double slope = (p2.value - p1.value) / static_cast<double>(yearDiff);
        const int targetDiff = static_cast<int>(targetYear) - static_cast<int>(p2.year);
        const double interpolatedValue = p2.value + slope * static_cast<double>(targetDiff);

        if (std::isfinite(interpolatedValue)) {
            interpolatedObservations.push_back(domain::Observation{
                key.first,
                key.second,
                targetYear,
                interpolatedValue
            });
        }
    }
    return interpolatedObservations;
}

/**
 * @brief Normalizes a single observation's value on a 0-100 scale using min-max bounds.
 * 
 * Scales the values first to protect against numerical overflow for finite numbers near 
 * DBL_MAX, then computes a normalized fraction bounded between 0 and 1. Respects 
 * whether higher values are better for the given metric before mapping the result 
 * to a 0-100 scale. Returns a neutral midpoint of 50.0 if the minimum and maximum bounds match.
 * 
 * @param value The raw observation value to normalize.
 * @param minimum The lowest value observed across the dataset for this metric.
 * @param maximum The highest value observed across the dataset for this metric.
 * @param higherIsBetter True if higher raw values represent a better score; false otherwise.
 * @return double The normalized score on a 0-100 scale.
 */
static double normalizeMetric(double value, double minimum, double maximum, bool higherIsBetter) {
    if (maximum == minimum) {
        return 50.0;
    }
    
    const double scale = std::max(std::abs(minimum), std::abs(maximum));
    const double low = minimum / scale;
    const double high = maximum / scale;
    const double scaledVal = value / scale;
    
    const double fraction = higherIsBetter
        ? (scaledVal - low) / (high - low)
        : (high - scaledVal) / (high - low);
        
    return 100.0 * std::clamp(fraction, 0.0, 1.0);
}

/**
 * @brief Accumulates and normalizes metric scores grouped by city and category.
 * 
 * Iterates through all metrics and available cities, determines the global 
 * Min-Max bounds for each metric, and normalizes observation values onto a 
 * 0-100 scale (respecting whether higher values are better). Aggregates the 
 * normalized scores into category sums, total observation counts, and tracks 
 * how many scores were derived via 2026 trend interpolation.
 * 
 * @param ctx Evaluation context containing metrics, city IDs, the latest observation lookup map, and interpolated key sets.
 * @return std::map<domain::CityId, std::map<Category, Average>> A nested map storing accumulated category scores and tracking stats per city.
 */
static std::map<domain::CityId, std::map<Category, Average>> accumulateCategoryScores(const EvaluationContext& ctx) {
    std::map<domain::CityId, std::map<Category, Average>> categories;

    for (const auto& metric : ctx.metrics) {
        std::vector<const domain::Observation*> available;
        
        for (const auto& cityId : ctx.cityIds) {
            const auto found = ctx.latest.find({cityId, metric.id});
            if (found != ctx.latest.end()) {
                available.push_back(found->second);
            }
        }
        if (available.empty()) continue;

        double minimum = available.front()->value;
        double maximum = minimum;
        for (const auto* obs : available) {
            minimum = std::min(minimum, obs->value);
            maximum = std::max(maximum, obs->value);
        }

        for (const auto* obs : available) {
            const double normalized = normalizeMetric(obs->value, minimum, maximum, metric.higherIsBetter);
            
            auto& avg = categories[obs->cityId][metric.category];
            avg.sum += normalized;
            ++avg.count;

            if (ctx.interpolatedKeys.count({obs->cityId, metric.id})) {
                ++avg.interpolatedCount;
            }
        }
    }
    return categories;
}

/**
 * @brief Computes final category averages and weighted overall scores for each city.
 * 
 * Iterates through all requested cities, averages the normalized metric scores within 
 * each category, applies user-defined category priority weights, and computes a 
 * weighted overall score. 
 * 
 * Categories with no available observations are omitted. If a city has observations 
 * in at least one category, an overall score is computed using the weights of only 
 * the available categories. If a city has no usable observations across all categories 
 * combined, its overall score is left empty (std::nullopt) rather than defaulting to a false zero.
 * 
 * @param cityIds A vector of all city identifiers being evaluated.
 * @param categories Accumulated normalized metric scores grouped by city and category.
 * @param priorities User-defined category weights (defaulting to 3 if unspecified).
 * @return domain::ScoreResult A structured result containing category scores and overall scores per city.
 */
static domain::ScoreResult calculateFinalScores(
    const std::vector<domain::CityId>& cityIds,
    const std::map<domain::CityId, std::map<Category, Average>>& categories,
    const domain::Priorities& priorities) 
{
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
                const int w = (weight == priorities.weights.end()) ? 3 : weight->second;
                
                weighted += value * w;
                totalWeight += w;
            }
        }

        if (totalWeight > 0.0) {
            city.overallScore = weighted / totalWeight;
        }
        result.scores.push_back(std::move(city));
    }
    return result;
}

/**
 * @brief Evaluates and computes weighted scores for a set of cities based on metrics and observations.
 * 
 * Validates inputs for duplicate IDs, weight ranges (1-5), and finite values. Filters out 
 * obsolete or unrequested data, extrapolates missing 2026 observation values using a local 
 * linear trend, maps the most recent observation per city/metric, normalizes metric scores 
 * on a 0-100 scale, and computes weighted category and overall scores.
 * 
 * @param observations A vector of pointers to raw historical and current observations.
 * @param metrics A vector of metric definitions containing category mappings and directionality flags.
 * @param priorities User-defined category priority weights (defaults to 3 if unspecified).
 * @param cityIds A vector of target city identifiers to include in the evaluation.
 * @return domain::ScoreResult A structured result containing category scores and weighted overall scores per city.
 * @throws std::invalid_argument If category weights are out of range [1, 5], or if duplicate cities, 
 *         duplicate metrics, or conflicting observations for the same city, metric, and year are detected.
 */
domain::ScoreResult ScoringService::score(
    const std::vector<const domain::Observation*>& observations,
    const std::vector<domain::Metric>& metrics,
    const domain::Priorities& priorities,
    const std::vector<domain::CityId>& cityIds) const {
    
    // Validate input category wights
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

   // Extract valid observations into a value vector (pre-reserving to prevent pointer invalidation)
    std::vector<domain::Observation> validObservations;
    validObservations.reserve(observations.size());
    for (const auto* obsPtr : observations) {
        if (obsPtr == nullptr || !std::isfinite(obsPtr->value)) {
            continue;
        }
        if (selectedCities.count(obsPtr->cityId) == 0 || definitions.count(obsPtr->metricId) == 0) {
            continue;
        }
        validObservations.push_back(*obsPtr);
    }

    // Generate 2026 interpolated observations and merge them safely
    std::vector<domain::Observation> projectedObservations = interpolate(validObservations);
    
    validObservations.reserve(validObservations.size() + projectedObservations.size());
    std::set<std::pair<domain::CityId, domain::MetricId>> interpolatedKeys;
    for (const auto& obs : projectedObservations) {
        interpolatedKeys.insert({obs.cityId, obs.metricId});
        validObservations.push_back(obs);
    }

    // Build latest map tracking the most recent observation per city/metric
    using Key = std::pair<domain::CityId, domain::MetricId>;
    std::map<Key, const domain::Observation*> latest;

    for (const auto& obs : validObservations) {
        Key key{obs.cityId, obs.metricId};
        const auto found = latest.find(key);

        if (found == latest.end() || obs.year > found->second->year) {
            latest[key] = &obs;
        } 
        else if (obs.year == found->second->year && obs.value != found->second->value) {
            throw std::invalid_argument("Conflicting observations for the same city, metric and year");
        }
    }

    // Accumulate scores and compute final results using the helper functions
    EvaluationContext context{metrics, cityIds, latest, interpolatedKeys};
    auto categories = accumulateCategoryScores(context);
    
    return calculateFinalScores(cityIds, categories, priorities);
}

}
