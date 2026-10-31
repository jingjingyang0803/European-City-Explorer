#pragma once

#include "domain/Ids.h"
#include "domain/City.h"
#include "domain/Metric.h"
#include "domain/Selection.h"

#include <vector>
#include <utility>

namespace domain {

struct Catalogue {
    const std::vector<City> cities;
    const std::vector<Metric> metrics;
};

// returns a city from a catalogue via its id (nullptr if city does not exist)
inline const City *findCity(const Catalogue &catalogue, CityId id) {
    for (const auto &city : catalogue.cities) {
        if (city.id == id) {
            return &city;
        }
    }
    return nullptr;
}

// returns a metric from a catalogue via its id (nullptr if metric does not exist)
inline const Metric *findMetric(const Catalogue &catalogue, MetricId id) {
    for (const auto &metric : catalogue.metrics) {
        if (metric.id == id) {
            return &metric;
        }
    }
    return nullptr;
}

// returns a full selection from a catalogue and a vector of years
inline Selection getFullSelection(const Catalogue &catalogue, std::vector<Year> years) {
    return Selection{
        catalogue.cities, 
        catalogue.metrics, 
        std::move(years)
    };
}
}
