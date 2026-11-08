#include "domain/Ids.h"
#include "domain/Catalogue.h"
#include "domain/Selection.h"
#include "domain/Category.h"
#include "domain/Source.h"

#include <fstream>
#include <stdexcept>
#include <utility>
#include <set>

#include <nlohmann/json.hpp>

namespace domain {

namespace internal {

// reads a json file
nlohmann::json readJsonFile(const std::string &path) {
    std::ifstream in(path);

    if (!in) {
        throw std::runtime_error("Error when reading json file: cannot find file " + path);
    }

    try {
        return nlohmann::json::parse(in);
    } catch (const nlohmann::json::exception &exception) {
        throw std::runtime_error("Error when reading json file: cannot parse " + std::string(exception.what()) + " in " + path);
    }
}

// parses a city in json format into a city struct
City parseCity(const nlohmann::json& json) {
    City city;

    city.id = json.at("id").get<int>();
    city.name = json.at("name").get<std::string>();
    city.countryCode = json.at("countryCode").get<std::string>();
    city.countryName = json.at("countryName").get<std::string>();

    city.latitude = json.at("latitude").get<double>();
    city.longitude = json.at("longitude").get<double>();

    const nlohmann::json& boundBoxJson = json.at("boundingBox");
    city.boundingBox = {
        boundBoxJson.at("south").get<double>(),
        boundBoxJson.at("west").get<double>(),
        boundBoxJson.at("north").get<double>(),
        boundBoxJson.at("east").get<double>()
    };

    city.eurostatCode = json.at("eurostatCode").get<std::string>();
    city.flag = json.at("flag").get<std::string>();

    return city;
}

// parses a metric in json format into a metric struct
Metric parseMetric(const nlohmann::json& json) {
    Metric metric;

    metric.id = json.at("id").get<int>();
    metric.category = categoryFromString(json.at("category").get<std::string>());
    metric.name = json.at("name").get<std::string>();
    metric.unit = json.at("unit").get<std::string>();
    metric.higherIsBetter = json.at("higherIsBetter").get<bool>();
    metric.source = sourceFromString(json.at("source").get<std::string>());
    metric.sourceRef = json.at("sourceRef").get<std::string>();

    return metric;
}

// generic function parsing an array containing json
template <typename T, typename Parser>
std::vector<T> parseArray(const nlohmann::json &jsonArray, const std::string &path, Parser parser) {
    if (!jsonArray.is_array()) {
        throw std::runtime_error(path + ": expected a JSON array");
    }

    std::vector<T> result;
    std::set<int> seenIds;

    for (const nlohmann::json &jsonEntry : jsonArray) {
        try {
            T parsedObject = parser(jsonEntry);

            if (!seenIds.insert(parsedObject.id).second) {
                throw std::runtime_error("duplicate id: " + std::to_string(parsedObject.id));
            }

            result.push_back(std::move(parsedObject));

        } catch (const std::exception &exception) {
            throw std::runtime_error(path + ": " + exception.what());
        }
    }

    return result;
}

}

// loads and returns a catalogue based on the paths given for the cities and metrics
Catalogue loadCatalogue(const std::string& citiesPath, const std::string& metricsPath) {
    Catalogue catalogue;

    catalogue.cities = internal::parseArray<City>(internal::readJsonFile(citiesPath), citiesPath, internal::parseCity);

    catalogue.metrics = internal::parseArray<Metric>(internal::readJsonFile(metricsPath), metricsPath, internal::parseMetric);

    return catalogue;
}


// returns a city from a catalogue via its id (nullptr if city does not exist)
const City *findCity(const Catalogue &catalogue, CityId id) {
    for (const auto &city : catalogue.cities) {
        if (city.id == id) {
            return &city;
        }
    }
    return nullptr;
}

// returns a metric from a catalogue via its id (nullptr if metric does not exist)
const Metric *findMetric(const Catalogue &catalogue, MetricId id) {
    for (const auto &metric : catalogue.metrics) {
        if (metric.id == id) {
            return &metric;
        }
    }
    return nullptr;
}

// returns the full selection from a catalogue
Selection getFullSelection(const Catalogue &catalogue) {
    Selection selection;

    for (const City &city : catalogue.cities) {
        selection.cities.push_back(city.id);
    }

    for (const Metric &metric : catalogue.metrics) {
        selection.metrics.push_back(metric.id);
    }

    selection.years = domain::allYears;

    return selection;
}

};