#include "http_layer/CityRoutes.h"
#include "service_layer/facade/CityExplorerFacade.h"

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <exception>
#include <stdexcept>
#include <string>

using json = nlohmann::json;

namespace {

// Parses a weight from a query parameter (whole number from 1 to 5).
// Anything else (text, decimals, too large, out of range) is an invalid
// weight and leads to HTTP 400.
int parseWeight(const std::string &key, const std::string &value) {
  const std::string message = "Invalid weight for category: " + key;

  size_t pos = 0;
  int weight = 0;

  try {
    weight = std::stoi(value, &pos);
  } catch (const std::exception &) {
    // not a number or too large
    throw std::invalid_argument(message);
  }

  if (pos != value.size() || weight < 1 || weight > 5) {
    // traling text or out of range
    throw std::invalid_argument(message);
  }

  return weight;
}

std::string failureReasonToString(domain::FailureReason reason) {
    switch (reason) {
        case domain::FailureReason::NotFound:
            return "NOT_FOUND";
        case domain::FailureReason::Timeout:
            return "TIMEOUT";
        case domain::FailureReason::ParseError:
            return "PARSE_ERROR";
        case domain::FailureReason::HttpError:
            return "HTTP_ERROR";
    }

    throw std::invalid_argument("Unknown failure reason");
}

};

void registerCityRoutes(httplib::Server &server, const service_layer::CityExplorerFacade &service) {

  // GET /api/cities
  server.Get("/api/cities", [&service](const httplib::Request &, httplib::Response &res) {
    json response;
    response["cities"] = json::array();

    for (const auto &city : service.cities()) {
      response["cities"].push_back({
        {"id", city.id},
        {"name", city.name},
        {"country", city.countryName},
        {"countryCode", city.countryCode},
        {"latitude", city.latitude},
        {"longitude", city.longitude}
      });
    }

    res.set_content(response.dump(), "application/json");
  });

  // GET /api/scores
  server.Get("/api/scores", [&service](const httplib::Request &req, httplib::Response &res) {
    try {
      // Default category weights: 3 (slider range 1–5), overwritten by query params
      domain::Priorities priorities;
      for (const auto category : kAllCategories) {
        const std::string key = categoryToString(category);

        priorities.weights[category] = req.has_param(key) ? parseWeight(key, req.get_param_value(key)) : 3;
      }

      json response;
      response["cities"] = json::array();
      response["failures"] = json::array();

      const domain::ScoreResult result = service.computeScores(priorities);

      response["totalSuccessfulFetches"] = result.totalSuccessfulFetches;
      response["totalFailures"] = result.totalFailures;

      for (const auto &city : result.scores) {

        // categories without a score are left out of the response
        json categoryScores = json::object();

        for (const auto &entry : city.categoryScores) {
          categoryScores[categoryToString(entry.first)] = entry.second;
        }

        const double overall = city.overallScore ? json(*city.overallScore) : json(nullptr);

        response["cities"].push_back({
          {"cityId", city.cityId},
          {"overallScore", overall},
          {"categoryScores", categoryScores}
        });
      }

      for (const auto& failure : result.failures) {
          response["failures"].push_back({
              {"cityId", failure.city},
              {"metricId", failure.metric},
              {"source", domain::sourceToString(failure.source)},
              {"year", static_cast<int>(failure.year)},
              {"reason", failureReasonToString(failure.reason)},
              {"detail", failure.detail}
          });
      }

      res.set_content(response.dump(), "application/json");

    } catch (const std::invalid_argument &error) {

      // Invalid query parameter: HTTP 400
      res.status = 400;

      res.set_content(
          json{{"error", "INVALID_WEIGHTS"}, {"message", error.what()}}.dump(),
          "application/json");

    } catch (const std::exception &error) {

      // Unexpected server error: HTTP 500
      res.status = 500;

      res.set_content(json{{"error", "INTERNAL_SERVER_ERROR"},
                           {"message", "Unable to calculate city scores"}}
                          .dump(),
                      "application/json");
    }
  });
}
