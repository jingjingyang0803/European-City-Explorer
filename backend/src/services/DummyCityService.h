#pragma once

#include "models/City.h"
#include "models/CityScore.h"

#include <array>
#include <vector>

namespace dummy {

const std::vector<City> &cities();

const std::vector<CityScore> &cityScores();

const std::array<const char *, 5> &categories();

double overallScore(const CityScore &city,
                    const std::array<double, 5> &weights);

} // namespace dummy