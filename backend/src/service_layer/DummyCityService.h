#pragma once

#include "domain/Catalogue.h"
#include "domain/City.h"
#include "domain/Scoring.h"

#include <vector>

namespace dummy {
// placeholder until real scoring exists 
class DummyCityService {
public:
    explicit DummyCityService(const domain::Catalogue &catalogue);

    const std::vector<domain::City> &cities() const {
        return catalogue_.cities;
    }

    const std::vector<domain::CityScore> &cityScores() const {
        return cityScores_;
    }

private:
    const domain::Catalogue &catalogue_;
    std::vector<domain::CityScore> cityScores_;
};

double overallScore(const domain::CityScore &city, const domain::Priorities &priorities);

}