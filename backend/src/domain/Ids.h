#pragma once
#include <cstdint>

namespace domain {

using Year = int;

enum class CityId {
    Helsinki = 1,
    Berlin = 2,
    Paris = 3,
    Stockholm = 4,
    Oslo = 5,
    Copenhagen = 6,
    Amsterdam = 7,
    Vienna = 8,
    Prague = 9,
    Warsaw = 10,
};

// placeholder metrics (to be exchanged later)
enum class MetricId {
    EmploymentRate = 1,
    CrimeRate = 2,
    RentPerSquaremeter = 3,
    SunshineHours = 4,
    PublicTransportStops = 5,
};

enum class Category {
    QualityOfLife = 1,
    Housing = 2,
    Mobility = 3,
    LabourMarket = 4,
    CultureAndTourism = 5
};

enum class Year : std::uint16_t {
    Y2023 = 2023,
    Y2024 = 2024,
    Y2025 = 2025,
    Y2026 = 2026,
};

}