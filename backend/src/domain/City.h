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

struct City {
    CityId id{};
    std::string name;
    std::string countryCode;
    double latitude{};
    double longitude{};
    BoundingBox boundingBox;
    std::string eurostatUrbanAuditCode;   // Urban Audit code (dwellings, cars, hotels)
    std::string eurostatSpatialRentCode;  // Spatial Rent code (rents)
    std::string flag;
};
}