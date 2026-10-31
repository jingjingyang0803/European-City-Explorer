
#include "routes/CityRoutes.h"
#include "services/DummyCityService.h"

#include <httplib.h>
#include <nlohmann/json.hpp>

#include <array>
#include <cmath>
#include <exception>
#include <stdexcept>
#include <string>

using json = nlohmann::json;

void registerCityRoutes(httplib::Server &server) {

  // GET /api/cities
  server.Get("/api/cities",
             [](const httplib::Request &, httplib::Response &res) {
               json response;
               response["cities"] = json::array();

               for (const auto &city : dummy::cities()) {
                 response["cities"].push_back({{"id", city.id},
                                               {"name", city.name},
                                               {"country", city.country},
                                               {"flag", city.flag},
                                               {"latitude", city.latitude},
                                               {"longitude", city.longitude}});
               }

               res.set_content(response.dump(), "application/json");
             });

  // GET /api/scores
  server.Get("/api/scores", [](const httplib::Request &req,
                               httplib::Response &res) {
    try {
      // Default category weights: 3 (slider range 1–5)
      std::array<double, 5> weights = {3, 3, 3, 3, 3};

      const auto &categories = dummy::categories();

      // Read individual query parameters
      for (size_t i = 0; i < categories.size(); ++i) {
        const std::string key = categories[i];

        if (req.has_param(key)) {
          const std::string value = req.get_param_value(key);

          size_t pos = 0;
          const double weight = std::stod(value, &pos);

          // Reject invalid or out-of-range weights
          if (pos != value.size() || !std::isfinite(weight) || weight < 1.0 ||
              weight > 5.0) {
            throw std::invalid_argument("Invalid weight for category: " + key);
          }

          weights[i] = weight;
        }
      }

      json response;
      response["cities"] = json::array();

      for (const auto &city : dummy::cityScores()) {

        json categoryScores = json::object();

        for (size_t i = 0; i < categories.size(); ++i) {
          categoryScores[categories[i]] = city.categoryScores[i];
        }

        const double overall = dummy::overallScore(city, weights);

        response["cities"].push_back({{"cityId", city.cityId},
                                      {"overallScore", overall},
                                      {"categoryScores", categoryScores}});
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
