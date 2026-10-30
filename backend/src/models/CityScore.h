#pragma once

#include <array>
#include <string>

struct CityScore {
  std::string cityId;
  std::array<double, 5> categoryScores;
};