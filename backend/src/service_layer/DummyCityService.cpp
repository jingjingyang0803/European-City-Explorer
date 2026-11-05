#include "DummyCityService.h"
#include "domain/Category.h"

#include <random>
#include <stdexcept>

namespace dummy {

DummyCityService::DummyCityService(const domain::Catalogue& catalogue) : catalogue_(catalogue) {
    // city scores are randomly generated (with a fixed seed)
    std::mt19937 random(42);
    std::uniform_int_distribution<int> distribution(40, 100);

    for (const domain::City& city : catalogue_.cities) {
        domain::CityScore score;
        score.cityId = city.id;

        for (Category category : kAllCategories) {
            score.categoryScores[category] = distribution(random);
        }

        cityScores_.push_back(std::move(score));
    }
}

// Calculates the overall score
double overallScore(const domain::CityScore &city,
                    const domain::Priorities &priorities) {
  double total = 0.0;
  double weighted = 0.0;

  // each map entry is a pair: first categry, second: weight
  for (const auto &entry : priorities.weights) {
    const auto score = city.categoryScores.find(entry.first);

    // skip categories for which a city doesn't have a score
    if (score == city.categoryScores.end()) {
      continue;
    }

    total += entry.second;
    weighted += score->second * entry.second;
  }

  if (total <= 0) {
    throw std::invalid_argument("Total weight must be positive");
  }

  return weighted / total;
}

} // namespace dummy