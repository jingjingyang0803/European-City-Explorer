#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <iostream>
#include <vector>
#include "../src/domain/Observation.h"
#include "../src/service_layer/scoring/ScoringService.h"
#include "../src/domain/Ids.h"

using Catch::Approx;
using namespace service_layer;

namespace {

domain::Observation makeObs(domain::CityId city, domain::MetricId metric, domain::Year year, double val) {
    return domain::Observation{city, metric, year, val};
}

} // namespace

TEST_CASE("ScoringService::score normalizes higherIsBetter and lowerIsBetter metrics", "[score]") {
    ScoringService service;
    const auto c1 = domain::CityId{1};
    const auto c2 = domain::CityId{2};
    const auto mHigher = domain::MetricId{101};
    const auto mLower = domain::MetricId{102};

    std::vector<domain::Metric> metrics;
    metrics.push_back(domain::Metric{
        mHigher,
        Category::QualityOfLife,
        "Life satisfaction",
        "index",
        true,
        domain::Source::Eurostat,
        "ref-101"
    });
    metrics.push_back(domain::Metric{
        mLower,
        Category::Housing,
        "Housing cost",
        "EUR/m2",
        false,
        domain::Source::Eurostat,
        "ref-102"
    });

    // mHigher: c1=80, c2=20 -> c1=100.0, c2=0.0
    // mLower:  c1=10, c2=50 -> lower is better, so c1=100.0, c2=0.0
    auto o1 = makeObs(c1, mHigher, domain::Year::Y2025, 80.0);
    auto o2 = makeObs(c2, mHigher, domain::Year::Y2025, 20.0);
    auto o3 = makeObs(c1, mLower, domain::Year::Y2025, 10.0);
    auto o4 = makeObs(c2, mLower, domain::Year::Y2025, 50.0);

    domain::Priorities priorities;
    priorities.weights[Category::QualityOfLife] = 2;
    priorities.weights[Category::Housing] = 2;

    const auto result = service.score({&o1, &o2, &o3, &o4}, metrics, priorities, {c1, c2});

    REQUIRE(result.scores.size() == 2);
    REQUIRE(result.scores[0].cityId == c1);
    REQUIRE(result.scores[0].categoryScores.at(Category::QualityOfLife) == Approx(100.0));
    REQUIRE(result.scores[0].categoryScores.at(Category::Housing) == Approx(100.0));
    REQUIRE(result.scores[0].overallScore == Approx(100.0));

    REQUIRE(result.scores[1].cityId == c2);
    REQUIRE(result.scores[1].categoryScores.at(Category::QualityOfLife) == Approx(0.0));
    REQUIRE(result.scores[1].categoryScores.at(Category::Housing) == Approx(0.0));
    REQUIRE(result.scores[1].overallScore == Approx(0.0));
}

TEST_CASE("ScoringService::score applies default weight 3 and ignores missing categories", "[score]") {
    ScoringService service;
    const auto c1 = domain::CityId{1};
    const auto c2 = domain::CityId{2};
    const auto m1 = domain::MetricId{1};
    const auto m2 = domain::MetricId{2};

    std::vector<domain::Metric> metrics;
    metrics.push_back(domain::Metric{
        m1,
        Category::LabourMarket,
        "Employment rate",
        "%",
        true,
        domain::Source::WorldBank,
        "ref-1"
    });
    metrics.push_back(domain::Metric{
        m2,
        Category::Mobility,
        "Transit access",
        "%",
        true,
        domain::Source::Overpass,
        "ref-2"
    });

    // m1: c1=100, c2=0 -> c1=100.0, c2=0.0 (Category::LabourMarket has no explicit priority -> weight 3)
    // m2: only c2 has an observation -> min=max=50 -> c2 gets neutral 50.0 in Mobility (weight 1)
    auto o1 = makeObs(c1, m1, domain::Year::Y2026, 100.0);
    auto o2 = makeObs(c2, m1, domain::Year::Y2026, 0.0);
    auto o3 = makeObs(c2, m2, domain::Year::Y2026, 50.0);

    domain::Priorities priorities;
    priorities.weights[Category::Mobility] = 1;

    const auto result = service.score({&o1, &o2, &o3}, metrics, priorities, {c1, c2});

    // c1 only has LabourMarket (score 100, weight 3) -> overall = 100.0
    REQUIRE(result.scores[0].categoryScores.count(Category::Mobility) == 0);
    REQUIRE(result.scores[0].overallScore == Approx(100.0));

    // c2 has LabourMarket (0, weight 3) and Mobility (50, weight 1) -> (0*3 + 50*1) / 4 = 12.5
    REQUIRE(result.scores[1].overallScore == Approx(12.5));
}

TEST_CASE("ScoringService::score leaves overallScore empty when a city has no observations", "[score]") {
    ScoringService service;
    const auto cActive = domain::CityId{1};
    const auto cNoData = domain::CityId{2};
    const auto m1 = domain::MetricId{10};

    std::vector<domain::Metric> metrics;
    metrics.push_back(domain::Metric{
        m1,
        Category::CultureEducationAndTourism,
        "Research output",
        "count",
        true,
        domain::Source::OpenAlex,
        "ref-10"
    });
    auto o1 = makeObs(cActive, m1, domain::Year::Y2025, 42.0);

    const auto result = service.score({&o1}, metrics, domain::Priorities{}, {cActive, cNoData});

    REQUIRE(result.scores.size() == 2);
    REQUIRE(result.scores[0].overallScore == Approx(50.0)); // single point -> min == max -> 50.0
    REQUIRE(result.scores[1].categoryScores.empty());
    REQUIRE_FALSE(result.scores[1].overallScore.has_value());
}

TEST_CASE("ScoringService::score filters nulls, non-finite values, and unselected cities or metrics", "[score]") {
    ScoringService service;
    const auto c1 = domain::CityId{1};
    const auto cUnselected = domain::CityId{99};
    const auto m1 = domain::MetricId{10};
    const auto mUnselected = domain::MetricId{88};

    std::vector<domain::Metric> metrics;
    metrics.push_back(domain::Metric{
        m1,
        Category::QualityOfLife,
        "Temperature metric",
        "C",
        true,
        domain::Source::OpenMeteo,
        "ref-10"
    });

    auto valid = makeObs(c1, m1, domain::Year::Y2026, 25.0);
    auto nanObs = makeObs(c1, m1, domain::Year::Y2026, std::numeric_limits<double>::quiet_NaN());
    auto infObs = makeObs(c1, m1, domain::Year::Y2026, std::numeric_limits<double>::infinity());
    auto wrongCity = makeObs(cUnselected, m1, domain::Year::Y2026, 9999.0);
    auto wrongMetric = makeObs(c1, mUnselected, domain::Year::Y2026, 9999.0);

    const auto result = service.score(
        {nullptr, &valid, &nanObs, &infObs, &wrongCity, &wrongMetric},
        metrics,
        domain::Priorities{},
        {c1}
    );

    REQUIRE(result.scores.size() == 1);
    REQUIRE(result.scores[0].overallScore == Approx(50.0));
}

TEST_CASE("ScoringService::score extrapolates 2026 and picks latest year per series", "[score]") {
    ScoringService service;
    const auto c1 = domain::CityId{1};
    const auto c2 = domain::CityId{2};
    const auto m1 = domain::MetricId{10};

    std::vector<domain::Metric> metrics;
    metrics.push_back(domain::Metric{
        m1,
        Category::Housing,
        "Housing metric",
        "EUR/m2",
        true,
        domain::Source::Eurostat,
        "ref-10"
    });

    // c1: 2023=10, 2025=20 -> slope = 5/yr -> extrapolated 2026 = 25.0
    // c2: 2024=5, 2026=15 -> 2026 already present -> latest is 15.0 (no extrapolation)
    // Bounds across latest: min=15.0 (c2 -> 0.0), max=25.0 (c1 -> 100.0)
    auto c1_2023 = makeObs(c1, m1, domain::Year::Y2023, 10.0);
    auto c1_2025 = makeObs(c1, m1, domain::Year::Y2025, 20.0);
    auto c2_2024 = makeObs(c2, m1, domain::Year::Y2024, 5.0);
    auto c2_2026 = makeObs(c2, m1, domain::Year::Y2026, 15.0);

    const auto result = service.score(
        {&c1_2023, &c1_2025, &c2_2024, &c2_2026},
        metrics,
        domain::Priorities{},
        {c1, c2}
    );

    REQUIRE(result.scores[0].overallScore == Approx(100.0));
    REQUIRE(result.scores[1].overallScore == Approx(0.0));
}

TEST_CASE("ScoringService::score throws invalid_argument on invalid inputs and conflicts", "[score]") {
    ScoringService service;
    const auto c1 = domain::CityId{1};
    const auto m1 = domain::MetricId{10};

    std::vector<domain::Metric> metrics;
    metrics.push_back(domain::Metric{
        m1,
        Category::QualityOfLife,
        "Metric 10",
        "unit",
        true,
        domain::Source::WorldBank,
        "ref-10"
    });

    SECTION("weight below 1 or above 5") {
        domain::Priorities low;
        low.weights[Category::QualityOfLife] = 0;
        REQUIRE_THROWS_AS(service.score({}, metrics, low, {c1}), std::invalid_argument);

        domain::Priorities high;
        high.weights[Category::QualityOfLife] = 6;
        REQUIRE_THROWS_AS(service.score({}, metrics, high, {c1}), std::invalid_argument);
    }

    SECTION("duplicate city IDs or duplicate metric IDs") {
        REQUIRE_THROWS_AS(service.score({}, metrics, domain::Priorities{}, {c1, c1}), std::invalid_argument);

        std::vector<domain::Metric> dupMetrics;
        dupMetrics.push_back(domain::Metric{
            m1,
            Category::QualityOfLife,
            "Metric A",
            "unit",
            true,
            domain::Source::Eurostat,
            "ref-a"
        });
        dupMetrics.push_back(domain::Metric{
            m1,
            Category::CultureEducationAndTourism,
            "Metric B",
            "unit",
            false,
            domain::Source::OpenAlex,
            "ref-b"
        });
        REQUIRE_THROWS_AS(service.score({}, dupMetrics, domain::Priorities{}, {c1}), std::invalid_argument);
    }

    SECTION("conflicting values for same city, metric, and year") {
        auto first = makeObs(c1, m1, domain::Year::Y2025, 10.0);
        auto second = makeObs(c1, m1, domain::Year::Y2025, 11.0);
        REQUIRE_THROWS_AS(
            service.score({&first, &second}, metrics, domain::Priorities{}, {c1}),
            std::invalid_argument
        );
    }
}