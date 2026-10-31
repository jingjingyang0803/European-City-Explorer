#pragma once

#include "domain/City.h"
#include "domain/Scoring.h"

#include <array>
#include <vector>

namespace dummy {

const std::vector<domain::City> &cities();

const std::vector<domain::CityScore> &cityScores();

const std::array<domain::Category, 5> &categories();

double overallScore(const domain::CityScore &city, const domain::Priorities &priorities);

}