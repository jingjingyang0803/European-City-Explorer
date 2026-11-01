#pragma once

#include "domain/Ids.h"
#include "domain/City.h"
#include "domain/Metric.h"
#include "domain/Selection.h"

#include <vector>
#include <utility>

namespace domain
{

    struct Catalogue
    {
        const std::vector<City> cities;
        const std::vector<Metric> metrics;

        Catalogue()
            : cities{
            { CityId::Vienna, "Vienna", "AUT", 48.2082, 16.3738, {48.11, 16.18, 48.32, 16.57}, "AT001C", "AT_CAP", "🇦🇹" },
            { CityId::Berlin, "Berlin", "DEU", 52.5200, 13.4050, {52.36, 13.08, 52.67, 13.76}, "DE001C", "DE_CAP", "🇩🇪" },
            { CityId::Helsinki, "Helsinki", "FIN", 60.1699, 24.9384, {60.13, 24.82, 60.29, 25.18}, "FI001C", "FI_CAP", "🇫🇮" },
            { CityId::Prague, "Prague", "CZE", 50.0755, 14.4378, {50.00, 14.22, 50.13, 14.70}, "CZ001C", "CZ_CAP", "🇨🇿" },
            { CityId::Amsterdam, "Amsterdam", "NLD", 52.3676, 4.9041, {52.31, 4.73, 52.43, 5.07}, "NL001C", "NL_DEL", "🇳🇱" },
            { CityId::Paris, "Paris", "FRA", 48.8566, 2.3522, {48.81, 2.22, 48.90, 2.46}, "FR001C", "FR_CAP", "🇫🇷" },
            { CityId::Stockholm, "Stockholm", "SWE", 59.3293, 18.0686, {59.27, 17.91, 59.41, 18.18}, "SE001C", "SE_CAP", "🇸🇪" },
            { CityId::Bern, "Bern", "CHE", 46.9480, 7.4474, {46.91, 7.38, 46.98, 7.49}, "CH001C", "CH_CAP", "🇨🇭" },
            { CityId::Tallinn, "Tallinn", "EST", 59.4370, 24.7536, {59.37, 24.57, 59.50, 24.90}, "EE001C", "EE_CAP", "🇪🇪" },
            { CityId::Oslo, "Oslo", "NOR", 59.9139, 10.7522, {59.85, 10.62, 59.98, 10.88}, "NO001C", "NO_CAP", "🇳🇴" },
            { CityId::Madrid, "Madrid", "ESP", 40.4168, -3.7038, {40.31, -3.83, 40.56, -3.52}, "ES001C", "ES_CAP", "🇪🇸" },
            { CityId::London, "London", "GBR", 51.5074, -0.1278, {51.38, -0.35, 51.67, 0.15}, "UK001C", "UK_CAP", "🇬🇧" },
            { CityId::Warsaw, "Warsaw", "POL", 52.2297, 21.0122, {52.09, 20.88, 52.36, 21.27}, "PL001C", "PL_CAP", "🇵🇱" },
            { CityId::Brussels, "Brussels", "BEL", 50.8503, 4.3517, {50.80, 4.29, 50.91, 4.43}, "BE001C", "BE_CAP", "🇧🇪" },
            { CityId::Ljubljana, "Ljubljana", "SVN", 46.0569, 14.5058, {46.01, 14.44, 46.11, 14.57}, "SI001C", "SI_CAP", "🇸🇮" },
            { CityId::Luxembourg, "Luxembourg", "LUX", 49.6116, 6.1319, {49.58, 6.07, 49.65, 6.18}, "LU001C", "LU_CAP", "🇱🇺" },
            { CityId::Vilnius, "Vilnius", "LTU", 54.6872, 25.2797, {54.62, 25.13, 54.75, 25.38}, "LT001C", "LT_CAP", "🇱🇹" },
            { CityId::Rome, "Rome", "ITA", 41.9028, 12.4964, {41.80, 12.38, 41.99, 12.62}, "IT001C", "IT_CAP", "🇮🇹" },
            { CityId::Riga, "Riga", "LVA", 56.9496, 24.1052, {56.88, 23.97, 57.08, 24.23}, "LV001C", "LV_CAP", "🇱🇻" },
            { CityId::Dublin, "Dublin", "IRL", 53.3498, -6.2603, {53.29, -6.38, 53.41, -6.11}, "IE001C", "IE_CAP", "🇮🇪" },
            { CityId::Zagreb, "Zagreb", "HRV", 45.8150, 15.9819, {45.75, 15.87, 45.87, 16.08}, "HR001C", "HR_CAP", "🇭🇷" },
            { CityId::Valletta, "Valletta", "MLT", 35.8997, 14.5148, {35.89, 14.50, 35.91, 14.52}, "MT001C", "MT_CAP", "🇲🇹" },
            { CityId::Sofia, "Sofia", "BGR", 42.6977, 23.3219, {42.63, 23.23, 42.75, 23.42}, "BG001C", "BG_CAP", "🇧🇬" }},

              metrics{
                  {MetricId::GdpPerCapita, Category::LabourMarket, "GDP per Capita", "USD", true, "World Bank"},
                  {MetricId::YouthUnemployment, Category::LabourMarket, "Youth Unemployment", "%", false, "World Bank"},
                  {MetricId::EmploymentRate, Category::LabourMarket, "Employment Rate", "%", true, "World Bank"},
                  {MetricId::LabourForceParticipation, Category::LabourMarket, "Labour Force Participation", "%", true, "World Bank"},
                  {MetricId::SelfEmployment, Category::LabourMarket, "Self-Employment Rate", "%", true, "World Bank"},
                  {MetricId::IncomeInequalityGini, Category::LabourMarket, "Income Inequality (Gini Index)", "index", false, "World Bank"},
                  {MetricId::LifeExpectancy, Category::QualityOfLife, "Life Expectancy", "years", true, "World Bank"},
                  {MetricId::Co2Emissions, Category::QualityOfLife, "CO2 Emissions per Capita", "metric tons", false, "World Bank"},
                  {MetricId::DailyMeanTemperature, Category::QualityOfLife, "Daily Mean Temperature", "°C", true, "Open-Meteo"},
                  {MetricId::Precipitation, Category::QualityOfLife, "Annual Precipitation", "mm", false, "Open-Meteo"},
                  {MetricId::SunshineDuration, Category::QualityOfLife, "Sunshine Duration", "hours", true, "Open-Meteo"},
                  {MetricId::AirPollutionPm25, Category::QualityOfLife, "Air Pollution (PM2.5)", "ug/m^3", false, "Open-Meteo"},
                  {MetricId::Hospitals, Category::QualityOfLife, "Hospitals Count", "count", true, "Overpass"},
                  {MetricId::Parks, Category::QualityOfLife, "Parks & Green Areas", "count", true, "Overpass"},
                  {MetricId::PoliceStations, Category::QualityOfLife, "Police Stations", "count", true, "Overpass"},
                  {MetricId::AverageRent, Category::Housing, "Average Rent Price", "EUR/m^2", false, "Eurostat"},
                  {MetricId::ConventionalDwellings, Category::Housing, "Conventional Dwellings", "dwellings", true, "Eurostat"},
                  {MetricId::RegisteredCars, Category::Mobility, "Registered Cars", "cars", false, "Eurostat"},
                  {MetricId::BusStops, Category::Mobility, "Bus Stops Count", "count", true, "Overpass"},
                  {MetricId::TrainAndMetroStations, Category::Mobility, "Train & Metro Stations", "count", true, "Overpass"},
                  {MetricId::CyclewaySegments, Category::Mobility, "Cycleway Segments", "count", true, "Overpass"},
                  {MetricId::EvChargingStations, Category::Mobility, "EV Charging Stations", "count", true, "Overpass"},
                  {MetricId::TouristArrivals, Category::CultureAndTourism, "Tourist Arrivals", "arrivals", true, "World Bank"},
                  {MetricId::HotelCapacity, Category::CultureAndTourism, "Hotel Capacity", "bed places", true, "Eurostat"},
                  {MetricId::Museums, Category::CultureAndTourism, "Museums Count", "count", true, "Overpass"},
                  {MetricId::Cinemas, Category::CultureAndTourism, "Cinemas Count", "count", true, "Overpass"},
                  {MetricId::UniversitiesAndHeis, Category::CultureAndTourism, "Higher Education Institutions", "institutions", true, "OpenAlex"},
                  {MetricId::ScholarlyPublications, Category::CultureAndTourism, "Scholarly Publications", "publications", true, "OpenAlex"},
                  {MetricId::AcademicCitations, Category::CultureAndTourism, "Academic Citations", "citations", true, "OpenAlex"}}
        {
        }
    };

    // returns a city from a catalogue via its id (nullptr if city does not exist)
    inline const City *findCity(const Catalogue &catalogue, CityId id)
    {
        for (const auto &city : catalogue.cities)
        {
            if (city.id == id)
            {
                return &city;
            }
        }
        return nullptr;
    }

    // returns a metric from a catalogue via its id (nullptr if metric does not exist)
    inline const Metric *findMetric(const Catalogue &catalogue, MetricId id)
    {
        for (const auto &metric : catalogue.metrics)
        {
            if (metric.id == id)
            {
                return &metric;
            }
        }
        return nullptr;
    }

    // returns a full selection from a catalogue and a vector of years
    inline Selection getFullSelection(const Catalogue &catalogue, std::vector<Year> years)
    {
        return Selection{
            catalogue.cities,
            catalogue.metrics,
            std::move(years)};
    }
}
