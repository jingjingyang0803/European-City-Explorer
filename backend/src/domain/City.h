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
    BoundingBox boundingBox;              // Coordinate limits (South, West, North, East) for Overpass API queries
    std::string eurostatUrbanAuditCode;   // Eurostat Urban Audit API code (e.g., DE001C) for the city-level demographic, housing, and infrastructure metrics
    std::string eurostatSpatialRentCode;  // Eurostat rents API code (e.g., DE_CAP) for the average rent metric
    std::string flag;
};
}