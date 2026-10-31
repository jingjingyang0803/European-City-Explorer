
#include "routes/CityRoutes.h"
#include "routes/ApiNames.h"
#include "services/DummyCityService.h"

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
};

void registerCityRoutes(httplib::Server &server) {

  // GET /api/cities
  server.Get("/api/cities", [](const httplib::Request &, httplib::Response &res) {
    json response;
    response["cities"] = json::array();

    for (const auto &city : dummy::cities()) {
      response["cities"].push_back({
        {"id", api::toKey(city.id)},
        {"name", city.name},
        {"country", city.countryCode},
        {"flag", city.flag},
        {"latitude", city.latitude},
        {"longitude", city.longitude}
      });
    }

    res.set_content(response.dump(), "application/json");
  });

  // GET /api/scores
  server.Get("/api/scores", [](const httplib::Request &req, httplib::Response &res) {
    try {
      const auto &categories = dummy::categories();

      // Default category weights: 3 (slider range 1–5)
      domain::Priorities priorities;
      for (const auto category : categories) {
        priorities.weights[category] = 3;
      }

      // Read individual query parameters
      for (const auto category : categories) {
        const std::string key = api::toKey(category);

        if (req.has_param(key)) {
          priorities.weights[category] = parseWeight(key, req.get_param_value(key));
        }
      }

      json response;
      response["cities"] = json::array();

      for (const auto &city : dummy::cityScores()) {

        // categories without a score are left out of the response
        json categoryScores = json::object();

        for (const auto &entry : city.categoryScores) {
          categoryScores[api::toKey(entry.first)] = entry.second;
        }

        const double overall = dummy::overallScore(city, priorities);

        response["cities"].push_back({
          {"cityId", api::toKey(city.cityId)},
          {"overallScore", overall},
          {"categoryScores", categoryScores}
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
