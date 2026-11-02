#pragma once

#include <string>
#include <cstdint>

namespace domain {

using CityId = std::string;
using MetricId = std::string;
using Year = std::uint16_t;

constexpr Year kFirstYear = 2023;
constexpr Year kLastYear = 2025;
}