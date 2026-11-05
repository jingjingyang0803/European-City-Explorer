#pragma once

#include <array>
#include <stdexcept>
#include <string>

/**
 * @brief Categories for metrics
 * 
 */
enum class Category {
    QualityOfLife,
    Housing,
    Mobility,
    LabourMarket,
    CultureEducationAndTourism
};

/**
 * @brief List of all categories for metrics
 */
constexpr std::array<Category, 5> kAllCategories = {
    Category::QualityOfLife,
    Category::LabourMarket,
    Category::CultureEducationAndTourism,
    Category::Housing,
    Category::Mobility
};

/**
 * @brief returns a string from a category input
 */
inline std::string categoryToString(Category category) {
    switch (category) {
        case Category::QualityOfLife:              return "quality_of_life";
        case Category::LabourMarket:               return "labour_market";
        case Category::CultureEducationAndTourism: return "culture_education_and_tourism";
        case Category::Housing:                    return "housing";
        case Category::Mobility:                   return "mobility";
    }

    throw std::invalid_argument("Unknown category");
}

/**
 * @brief returns a category from a string input
 */
inline Category categoryFromString(const std::string &value) {
    for (Category category : kAllCategories) {
        if (categoryToString(category) == value) {
            return category;
        }
    }

    throw std::invalid_argument("Unknown category: " + value);
}