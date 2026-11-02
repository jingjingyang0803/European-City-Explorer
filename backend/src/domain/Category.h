#pragma once

#include <array>
#include <stdexcept>
#include <string>

enum class Category {
    QualityOfLife,
    Housing,
    Mobility,
    LabourMarket,
    CultureEducationAndTourism
};

constexpr std::array<Category, 5> kAllCategories = {
    Category::QualityOfLife,
    Category::LabourMarket,
    Category::CultureEducationAndTourism,
    Category::Housing,
    Category::Mobility
};

// returns a string from a category input
inline std::string categoryToString(Category category) {
    switch (category) {
        case Category::QualityOfLife:              return "QualityOfLife";
        case Category::LabourMarket:               return "LabourMarket";
        case Category::CultureEducationAndTourism: return "CultureEducationAndTourism";
        case Category::Housing:                    return "Housing";
        case Category::Mobility:                   return "Mobility";
    }

    throw std::invalid_argument("Unknown category");
}

// returns a category from a string input
inline Category categoryFromString(const std::string &value) {
    for (Category category : kAllCategories) {
        if (categoryToString(category) == value) {
            return category;
        }
    }

    throw std::invalid_argument("Unknown category: " + value);
}