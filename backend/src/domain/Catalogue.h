#pragma once

#include "domain/Ids.h"
#include "domain/City.h"
#include "domain/Metric.h"
#include "domain/Selection.h"

#include <string>
#include <vector>

namespace domain
{

struct Catalogue
{
    std::vector<City> cities;
    std::vector<Metric> metrics;
};

    
Catalogue loadCatalogue(const std::string& citiesPath, const std::string& metricsPath);

const City *findCity(const Catalogue &catalogue, CityId id);

const Metric *findMetric(const Catalogue &catalogue, MetricId id);

Selection getFullSelection(const Catalogue &catalogue);
}
