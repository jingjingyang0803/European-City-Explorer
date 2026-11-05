#pragma once

#include <string>
#include <array>
#include <stdexcept>

namespace domain {

/**
 * @brief Sources for metrics
 */
enum class Source {
    Eurostat = 1,
    WorldBank = 2,
    OpenMeteo = 3,
    Overpass = 4
};

/**
 * @brief List of all sources for metrics
 */
constexpr std::array<Source, 4> kAllSources = {
    Source::Eurostat,
    Source::WorldBank,
    Source::OpenMeteo,
    Source::Overpass
};

/**
 * @brief returns a string from a source input
 */
inline std::string sourceToString(Source source) {
    switch (source) {
        case Source::Eurostat:      return "eurostat";
        case Source::WorldBank:     return "worldbank";
        case Source::OpenMeteo:     return "openmeteo";
        case Source::Overpass:      return "overpass";
    }

    throw std::invalid_argument("Unknown source");
}

/**
 * @brief returns a source from a string input
 */
inline Source sourceFromString(const std::string &value) {
    for (Source source : kAllSources) {
        if (sourceToString(source) == value) {
            return source;
        }
    }

    throw std::invalid_argument("Unknown source: " + value);
}

}