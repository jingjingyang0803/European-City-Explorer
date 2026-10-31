#pragma once
 
#include "domain/Ids.h"
 
#include <stdexcept>
#include <string>
 
// These are the names used in the HTTP API (JSON fields and query parameters).
// The domain only knows enums, the API talks in strings.
// This is only a quick solution to keep the backend compilable
namespace api {
 
    inline std::string toKey(domain::CityId id) {
        switch (id) {
            case domain::CityId::Helsinki:   return "helsinki";
            case domain::CityId::Berlin:     return "berlin";
            case domain::CityId::Paris:      return "paris";
            case domain::CityId::Stockholm:  return "stockholm";
            case domain::CityId::Oslo:       return "oslo";
            case domain::CityId::Copenhagen: return "copenhagen";
            case domain::CityId::Amsterdam:  return "amsterdam";
            case domain::CityId::Vienna:     return "vienna";
            case domain::CityId::Prague:     return "prague";
            case domain::CityId::Warsaw:     return "warsaw";
        }
        throw std::logic_error("Unknown CityId");
    }
 
    inline std::string toKey(domain::Category category) {
        switch (category) {
            case domain::Category::QualityOfLife:     return "quality_of_life";
            case domain::Category::Housing:           return "housing";
            case domain::Category::Mobility:          return "mobility";
            case domain::Category::LabourMarket:      return "labour_market";
            case domain::Category::CultureAndTourism: return "culture_tourism";
        }
        throw std::logic_error("Unknown Category");
    }
 
}