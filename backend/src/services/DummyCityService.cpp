#include "services/DummyCityService.h"

#include <numeric>
#include <stdexcept>

namespace dummy {
namespace {

// City information
// This needes to be replaced with actual city data if available
const std::vector<City> kCities = {
    {"helsinki", "Helsinki", "Finland", "🇫🇮", 60.1699, 24.9384},
    {"tampere", "Tampere", "Finland", "🇫🇮", 61.4978, 23.7610},
    {"berlin", "Berlin", "Germany", "🇩🇪", 52.5200, 13.4050},
    {"paris", "Paris", "France", "🇫🇷", 48.8566, 2.3522},
    {"stockholm", "Stockholm", "Sweden", "🇸🇪", 59.3293, 18.0686},
    {"oslo", "Oslo", "Norway", "🇳🇴", 59.9139, 10.7522},
    {"copenhagen", "Copenhagen", "Denmark", "🇩🇰", 55.6761, 12.5683},
    {"amsterdam", "Amsterdam", "Netherlands", "🇳🇱", 52.3676, 4.9041},
    {"vienna", "Vienna", "Austria", "🇦🇹", 48.2082, 16.3738},
    {"prague", "Prague", "Czechia", "🇨🇿", 50.0755, 14.4378},
    {"warsaw", "Warsaw", "Poland", "🇵🇱", 52.2297, 21.0122}};

// Dummy category scores
const std::vector<CityScore> kCityScores = {
    {"helsinki", {90, 65, 95, 85, 80}},   {"tampere", {88, 85, 75, 78, 70}},
    {"berlin", {80, 60, 92, 88, 95}},     {"paris", {82, 45, 94, 86, 98}},
    {"stockholm", {91, 56, 91, 89, 87}},  {"oslo", {93, 52, 88, 91, 83}},
    {"copenhagen", {92, 55, 96, 87, 89}}, {"amsterdam", {87, 49, 94, 86, 93}},
    {"vienna", {94, 76, 92, 84, 93}},     {"prague", {83, 80, 84, 79, 91}},
    {"warsaw", {78, 77, 83, 81, 80}}};

const std::array<const char *, 5> kCategories = {"quality_of_life", "housing",
                                                 "mobility", "labour_market",
                                                 "culture_tourism"};

} // namespace

const std::vector<City> &cities() { return kCities; }

const std::vector<CityScore> &cityScores() { return kCityScores; }

const std::array<const char *, 5> &categories() { return kCategories; }

double overallScore(const CityScore &city,
                    const std::array<double, 5> &weights) {
  const double total = std::accumulate(weights.begin(), weights.end(), 0.0);

  if (total <= 0) {
    throw std::invalid_argument("Total weight must be positive");
  }

  double weighted = 0.0;

  for (size_t i = 0; i < weights.size(); ++i) {
    weighted += city.categoryScores[i] * weights[i];
  }

  return weighted / total;
}

} // namespace dummy