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
 * name: human readable city name
 * TODO: boundingBox:
 * TODO: eurostatUrbanAuditCode:
 * TODO: eurostatSpatialRentCode:
 * TODO: flag: 
 */
struct City {
    CityId id{};
    std::string name;
    std::string countryCode;              // ISO 3 letter country code (e.g., ESP, DEU) for the WorldBank API (Life Expectancy, GDP, Employment Rate) metrics
    double latitude{};
    double longitude{};
    BoundingBox boundingBox;
    std::string eurostatCode;
    std::string flag;
};
}