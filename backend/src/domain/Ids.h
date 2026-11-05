#pragma once

#include <string>
#include <vector>

namespace domain {

using CityId = int;
using MetricId = int;

/**
 * @brief Years for which metric data will be requested
 * 
 */
enum class Year {
    Y2018 = 2018,
    Y2019 = 2019,
    Y2020 = 2020,
    Y2021 = 2021,
    Y2022 = 2022,
    Y2023 = 2023,
    Y2024 = 2024,
    Y2025 = 2025
};

inline std::vector<Year> allYears = {
    Year::Y2023,
    Year::Y2024,
    Year::Y2025
};
}