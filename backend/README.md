# European City Explorer (team four) – Backend

> Note: Detailed explanations for the setup or the frontend can be found in the corresponding README.md files inside the directories. This file focuses on the frontend of the application.
>
> - [README.md for the instructions and overview](../README.md)
> - [README.md for the frontend](/frontend/README.md)

## Temporary Frontend-Testing API

These two temporary APIs provide dummy city data and scores for frontend development and testing before the actual backend data fetching and scoring logic is implemented.

- **GET /api/cities** – Returns city information, including names, countries, flags, and coordinates, for displaying markers on the map.
- **GET /api/scores** – Returns all cities' category scores and calculates overall scores based on the provided category weights. This allows the frontend to test preference changes, rankings, and city score displays.

### API Testing

Once the backend server is running, the APIs can be tested directly in a browser:

- [http://localhost:8080/api/cities](http://localhost:8080/api/cities)
- [http://localhost:8080/api/scores](http://localhost:8080/api/scores)

**Default Category Weights**

When calling `/api/scores` without query parameters, the backend automatically uses the default weight of `3` for all five categories.

This is equivalent to:

```http
GET /api/scores?quality_of_life=3&housing=3&mobility=3&labour_market=3&culture_tourism=3
```

All five parameters are optional, with values ranging from **1 to 5**. If a parameter is omitted, its default value of `3` is used.

**Test different preference weights**

[http://localhost:8080/api/scores?quality_of_life=5&housing=1&mobility=3&labour_market=3&culture_tourism=3](http://localhost:8080/api/scores?quality_of_life=5&housing=1&mobility=3&labour_market=3&culture_tourism=3)

Changing the weights should update the overall scores while keeping the category scores unchanged.

### Project Structure

```text
backend/
├── CMakeLists.txt
└── src/
    ├── main.cpp
    ├── models/
    │   └── City.h
    ├── routes/
    │   ├── CityRoutes.h
    │   └── CityRoutes.cpp
    ├── services/
    │   ├── DummyCityService.h
    │   └── DummyCityService.cpp
    └── api_clients/
```

### File Responsibilities

| File                            | Description                                                                                                                             |
| ------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------- |
| `main.cpp`                      | Initializes the HTTP server, registers API routes, and starts listening for requests.                                                   |
| `models/City.h`                 | Defines the City and CityScore structs, storing city information (ID, name, country, flag, coordinates) and category scores separately. |
| `routes/CityRoutes.h`           | Declares the function for registering city-related HTTP endpoints.                                                                      |
| `routes/CityRoutes.cpp`         | Handles GET requests, parses query parameters, and returns JSON responses.                                                              |
| `services/DummyCityService.h`   | Declares functions for accessing dummy data and calculating overall scores.                                                             |
| `services/DummyCityService.cpp` | Stores temporary city and category score data and implements weighted score calculation.                                                |
| `CMakeLists.txt`                | Configures the build and includes the required C++ source files.                                                                        |

**Note:** These APIs are temporary and will be connected to the actual backend services later. Backend setup, running instructions, and UI details are documented elsewhere.
