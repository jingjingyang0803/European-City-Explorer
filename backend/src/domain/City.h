#pragma once

#include "domain/Ids.h"

#include <string>

namespace domain {

struct BoundingBox {
    double south{};
    double west{};
    double north{};
    double east{};
};

/**
 * @brief Defines a city
 * id: unique identifier for the city
 * name: human readable city name
 * latitude: latitude of the city
 * longitude: longitude of the city
 * country code: ISO 3 letter country code (e.g., ESP, DEU) for the WorldBank API (Life Expectancy, GDP, Employment Rate) metrics
 * boundingBox: coordinate limits (south, west, north, east)
 * eurostatCode: Eurostat code for the city (e.g., DE001C)
 * flag: flag icon of the city
 */
struct City {
    CityId id{};
    std::string name;
    std::string countryCode;
    std::string countryName;
    double latitude{};
    double longitude{};
    BoundingBox boundingBox;
    std::string eurostatCode;
    std::string flag;
};
}