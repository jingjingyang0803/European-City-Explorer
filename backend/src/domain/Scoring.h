#pragma once

#include "domain/Ids.h"
#include "domain/Category.h"
#include "domain/SourceFailure.h"

#include <map>
#include <optional>
#include <vector>

namespace domain {

/**
 * @brief Defines the weights for each category in the scoring calculation
 */
struct Priorities {
    std::map<Category, int> weights;
};

/**
 * @brief Defines the score for a city
 * cityId: the id of the city
 * categoryScores: the scores for each category
 * overallScore: the overall score for the city (optional, as it may not be calculated)
 */
struct CityScore {
    CityId cityId{};
    std::map<Category, double> categoryScores;
    std::optional<double> overallScore;
};

/**
 * @brief The result of a scoring operation
 * scores: the scores for each city
 */
struct ScoreResult {
    std::vector<CityScore> scores;
    std::vector<SourceFailure> failures;
    int totalSuccessfulFetches{};
    int totalFailures{};
};
}