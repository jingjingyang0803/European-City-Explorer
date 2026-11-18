#pragma once

#include <string>
#include <vector>

namespace domain {

/**
 * @brief Unique identifier for a city
 */
using CityId = int;

/**
 * @brief Unique identifier for a metric
 */
using MetricId = int;

/**
 * @brief Years enum contaiing all years which can be used for metric data requests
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
    Y2025 = 2025,
    Y2026 = 2026
};

/**
 * @brief List of all years which are actually used for metric data requests
 * 
 */
inline std::vector<Year> allYears = {
    Year::Y2018,
    Year::Y2019,
    Year::Y2020,
    Year::Y2021,
    Year::Y2022,
    Year::Y2023,
    Year::Y2024,
    Year::Y2025
};
}