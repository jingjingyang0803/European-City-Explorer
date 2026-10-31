#include "services/DummyCityService.h"

#include <numeric>
#include <stdexcept>

namespace dummy {
namespace {

using domain::Category;
using domain::City;
using domain::CityId;
using domain::CityScore;

// City information
// This needes to be replaced with actual city data if available
// Field order: id, name, countryCode, latitute, longitude, boundingBox, eurostatCode, flag
// The bounding box and Eurostat code are only needed by the real adapters, so they are empty here
const std::vector<City> kCities = {
  {CityId::Helsinki, "Helsinki", "FI", 60.1699, 24.9384, {}, "", "🇫🇮"},
  {CityId::Berlin, "Berlin", "DE", 52.5200, 13.4050, {}, "", "🇩🇪"},
  {CityId::Paris, "Paris", "FR", 48.8566, 2.3522, {}, "", "🇫🇷"},
  {CityId::Stockholm, "Stockholm", "SE", 59.3293, 18.0686, {}, "", "🇸🇪"},
  {CityId::Oslo, "Oslo", "NO", 59.9139, 10.7522, {}, "", "🇳🇴"},
  {CityId::Copenhagen, "Copenhagen", "DK", 55.6761, 12.5683, {}, "", "🇩🇰"},
  {CityId::Amsterdam, "Amsterdam", "NL", 52.3676, 4.9041, {}, "", "🇳🇱"},
  {CityId::Vienna, "Vienna", "AT", 48.2082, 16.3738, {}, "", "🇦🇹"},
  {CityId::Prague, "Prague", "CZ", 50.0755, 14.4378, {}, "", "🇨🇿"},
  {CityId::Warsaw, "Warsaw", "PL", 52.2297, 21.0122, {}, "", "🇵🇱"}
};

// The categories in a fixed order. The dummy scores below are written in exactly
// Important: the categories must be defined before the city scores, because makeScore uses them
const std::array<Category, 5> kCategories = {
  Category::QualityOfLife,
  Category::Housing,
  Category::Mobility,
  Category::LabourMarket,
  Category::CultureAndTourism
};

// Turns five values (in the order of the categories) into a City score
CityScore makeScore(CityId cityId, const std::array<double, 5> &values) {
  CityScore score;
  score.cityId = cityId;

  for (std::size_t i = 0; i < kCategories.size(); ++i) {
    score.categoryScores[kCategories[i]] = values[i];
  }

  return score;
}

// Dummy category scores
const std::vector<CityScore> kCityScores = {
    makeScore(CityId::Helsinki, {90, 65, 95, 85, 80}),
    makeScore(CityId::Berlin, {80, 60, 92, 88, 95}),
    makeScore(CityId::Paris, {82, 45, 94, 86, 98}),
    makeScore(CityId::Stockholm, {91, 56, 91, 89, 87}),
    makeScore(CityId::Oslo, {93, 52, 88, 91, 83}),
    makeScore(CityId::Copenhagen, {92, 55, 96, 87, 89}),
    makeScore(CityId::Amsterdam, {87, 49, 94, 86, 93}),
    makeScore(CityId::Vienna, {94, 76, 92, 84, 93}),
    makeScore(CityId::Prague, {83, 80, 84, 79, 91}),
    makeScore(CityId::Warsaw, {78, 77, 83, 81, 80})
  };

} // namespace

const std::vector<City> &cities() { return kCities; }

const std::vector<CityScore> &cityScores() { return kCityScores; }

const std::array<domain::Category, 5> &categories() { return kCategories; }

// Calculates the overall score
double overallScore(const domain::CityScore &city, const domain::Priorities &priorities) {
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