#pragma once

#include <array>
#include <string>

// Basic city information
struct City {
  std::string id;
  std::string name;
  std::string country;
  std::string flag;

  double latitude;
  double longitude;
};

// City scoring data
struct CityScore {
  std::string cityId;
  std::array<double, 5> categoryScores;
};