#pragma once
 
#include "domain/Ids.h"
#include "domain/Category.h"
 
#include <map>
#include <optional>
#include <vector>

namespace domain {

struct Priorities {
    std::map<Category, int> weights;
};

struct CityScore {
    CityId cityId{};
    std::map<Category, double> categoryScores;
    std::optional<double> overallScore;
};

struct ScoreResult {
    std::vector<CityScore> scores;
};
}