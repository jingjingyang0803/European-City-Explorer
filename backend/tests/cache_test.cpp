#include <catch2/catch_test_macros.hpp>
#include <iostream>
#include <vector>
#include "../src/data_layer/storage/ObservationCache.h" 
#include "../src/domain/Observation.h"
#include "../src/domain/Ids.h"

TEST_CASE("Cache basic Observation insertion and retrieval" "[cache][insertion]") {
    data_layer::ObservationCache cache;
    std::vector<domain::Observation> obs;

    obs.push_back(domain::Observation{domain::CityId(4), domain::MetricId(20), domain::Year(2026), 67});
    obs.push_back(domain::Observation{domain::CityId(4), domain::MetricId(21), domain::Year(2026), 66});
    obs.push_back(domain::Observation{domain::CityId(4), domain::MetricId(20), domain::Year(2025), 30});
    obs.push_back(domain::Observation{domain::CityId(3), domain::MetricId(20), domain::Year(2026), 60});

    SECTION("New items can be inserted and retrieved") {
        cache.store(obs);

        // Feed in some dummy observations
        auto obs1 = cache.lookup(domain::CityId(4), domain::MetricId(20), domain::Year(2026));
        auto obs2 = cache.lookup(domain::CityId(4), domain::MetricId(20), domain::Year(2025));
        auto obs3 = cache.lookup(domain::CityId(4), domain::MetricId(21), domain::Year(2026));
        auto obs4 = cache.lookup(domain::CityId(3), domain::MetricId(20), domain::Year(2026));

        // Check values are correct, in separate order to insertion
        REQUIRE(obs1->value != NULL);
        CHECK(obs1->value == 67);

        REQUIRE(obs2->value != NULL);
        CHECK(obs2->value == 30);

        REQUIRE(obs3->value != NULL);
        CHECK(obs3->value == 66);

        REQUIRE(obs4->value != NULL);
        CHECK(obs4->value == 60);
    }
    
    SECTION("Retrieving a non-existent observation returns nullptr") {
        // Doesnt exist at all
        auto missing1 = cache.lookup(domain::CityId(1), domain::MetricId(1), domain::Year(2026));
        CHECK(missing1 == nullptr);
        
        // Partial match
        auto missing2 = cache.lookup(domain::CityId(4), domain::MetricId(1), domain::Year(2026));
        CHECK(missing2 == nullptr);
    }
    
}

TEST_CASE("Trying to access empty ObservationCache", "[cache][empty]") {
    data_layer::ObservationCache cache;


    SECTION("Accessing cache with nothing inside") {

        auto obs1 = cache.lookup(domain::CityId(4), domain::MetricId(20), domain::Year(2026));
        auto obs2 = cache.lookup(domain::CityId(4), domain::MetricId(20), domain::Year(2025));

        // Verify one item was evicted and the new one exists
        CHECK(obs1 == nullptr);


        REQUIRE(obs2->value != NULL);
        CHECK(obs2->value == 30);
    }
}


    