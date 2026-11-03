#pragma once
#include <cstdint>

namespace domain {

/**
 * @brief List of cities being used
 * 
 */
enum class CityId {
    Vienna = 1,
    Berlin = 2,
    Helsinki = 3,
    Prague = 4,
    Amsterdam = 5,
    Paris = 6,
    Stockholm = 7,
    Bern = 8,
    Tallinn = 9,
    Oslo = 10,
    Madrid = 11,
    London = 12,
    Warsaw = 13,
    Brussels = 14,
    Ljubljana = 15,
    Luxembourg = 16,
    Vilnius = 17,
    Rome = 18,
    Riga = 19,
    Dublin = 20,
    Zagreb = 21,
    Valletta = 22,
    Sofia = 23
};

/**
 * @brief list of metrics being used
 * 
 */
enum class MetricId {
    // Labour Market
    GdpPerCapita = 1,
    YouthUnemployment = 2,
    EmploymentRate = 3,
    LabourForceParticipation = 4,
    SelfEmployment = 5,
    IncomeInequalityGini = 6,

    // Quality of Life
    LifeExpectancy = 7,
    Co2Emissions = 8,
    DailyMeanTemperature = 9,
    Precipitation = 10,
    SunshineDuration = 11,
    AirPollutionPm25 = 12,
    Hospitals = 13,
    Parks = 14,
    PoliceStations = 15,

    // Housing
    AverageRent = 16,
    ConventionalDwellings = 17,

    // Mobility
    RegisteredCars = 18,
    BusStops = 19,
    TrainAndMetroStations = 20,
    CyclewaySegments = 21,
    EvChargingStations = 22,

    // Culture and Tourism
    TouristArrivals = 23,
    HotelCapacity = 24,
    Museums = 25,
    Cinemas = 26,
    UniversitiesAndHeis = 27,
    ScholarlyPublications = 28,
    AcademicCitations = 29
};

/**
 * @brief scoring categories being used
 * 
 */
enum class Category {
    QualityOfLife = 1,
    Housing = 2,
    Mobility = 3,
    LabourMarket = 4,
    CultureAndTourism = 5
};

/**
 * @brief Years for which metric data will be requested
 * 
 */
enum class Year {
    Y2018 = 2018,
    Y2019 = 2019,
    Y2020 = 2020,
    Y2021 = 2021,
    Y2022 = 2022,
    Y2023 = 2023,
    Y2024 = 2024,
    Y2025 = 2025,
    Y2026 = 2026,
};

}