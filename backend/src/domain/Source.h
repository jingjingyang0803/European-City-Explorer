#pragma once

#include <cstdint>
#include <string_view>

namespace domain {

enum class Source {
    Eurostat = 1,
    CitiesPortal = 2,
    OpenMeteo = 3,
};

constexpr std::string_view toString(Source s) {
    switch (s) {
        case Source::Eurostat:     return "Eurostat";
        case Source::CitiesPortal: return "CitiesPortal";
        case Source::OpenMeteo:    return "OpenMeteo";
    }
    return "Unknown";
}

}