# European City Explorer – Backend

> Note: Detailed explanations to the frontend can be found in the corresponding README file inside the frontend directory. An overview on the project can be found from the README file inside the root of this repository.
>
> - [README.md for the frontend](/frontend/README.md)
> - [README.md for the project overview](../README.md)

The backend is written in C++ and provides city information and scores to the frontend.

It is being extended to retrieve, store, and process real city data from external sources.

## Technologies

- **C++17** – Backend implementation
- **CMake 3.20+** – Build system
- **cpp-httplib** – HTTP server and API routes
- **nlohmann/json** – JSON handling
- **libcurl** – External API calls
- **CMake FetchContent** – Dependency management

## Run Locally

### Prerequisites

- C++17-compatible compiler
- CMake 3.20 or later
- Node.js and npm (for npm scripts)
- Internet connection for the first dependency download and external API calls

### Option 1: Using npm Scripts (Recommended)

From the project root:

**macOS / Linux:**

```bash
npm run backend:unix
```

**Windows:**

```bash
npm run backend:windows
```

To build without starting the server:

```bash
npm run backend:build
```

### Option 2: Using CMake Manually

From the project root:

```bash
cd backend
cmake -S . -B build
cmake --build build --config Release
```

Run on macOS / Linux:

```bash
./build/bin/backend
```

Run on Windows:

```powershell
.\build\bin\backend.exe
```

The backend runs at `http://localhost:8080`.

## API Endpoints

The current endpoints use temporary dummy data for frontend development.

| Endpoint          | Description                                   |
| ----------------- | --------------------------------------------- |
| `GET /api/cities` | Returns city information for the map.         |
| `GET /api/scores` | Returns category and weighted overall scores. |

### Query Parameters

`/api/scores` accepts five optional weights (1–5, default 3):

- `quality_of_life`
- `housing`
- `mobility`
- `labour_market`
- `culture_education_and_tourism`

Example:

```http
GET /api/scores?quality_of_life=5&housing=2
```

### Test the API

```bash
curl http://localhost:8080/api/cities
curl http://localhost:8080/api/scores
```

## Backend Architecture

The backend separates HTTP handling, business logic, and data access. Shared models in `domain/` are used across these layers.

```mermaid
flowchart TB
    Frontend["Frontend"]

    subgraph HTTP["HTTP Layer"]
        Routes["CityRoutes"]
    end

    subgraph Service["Service Layer"]
        Dummy["DummyCityService"]
        Facade["CityExplorerFacade (planned)"]
        Scoring["ScoringService (planned)"]
        Interface["IObservationProvider"]
    end

    subgraph Data["Data Layer"]
        Provider["ObservationProvider (in progress)"]
        Cache["ObservationCache"]
        Ingestor["ObservationIngestor (in progress)"]
        Writer["IObservationWriter"]
        Adapter["ISourceAdapter"]
        External["External Data Sources (planned)"]
    end

    Frontend --> Routes
    Routes --> Dummy
    Routes -.-> Facade
    Facade -.-> Scoring
    Facade -.-> Interface
    Interface -.-> Provider
    Provider --> Cache

    External -.-> Adapter
    Adapter -.-> Ingestor
    Ingestor --> Writer
    Writer -.-> Cache
```

**Solid arrows** show existing dependencies or calls. **Dashed arrows** show planned or incomplete integrations.

Currently, `CityRoutes` uses `DummyCityService`.

The intended architecture will use `CityExplorerFacade` to coordinate observation retrieval and scoring.

The data ingestion workflow is separate from HTTP request handling.

## Project Structure

```text
backend/
├── CMakeLists.txt                          # Build configuration and dependencies
├── README.md
└── src/
    ├── main.cpp                            # Starts the HTTP server
    │
    ├── http_layer/                         # HTTP API layer
    │   └── CityRoutes.*                    # Handles requests and JSON responses
    │
    ├── service_layer/                      # Business logic layer
    │   ├── DummyCityService.*              # Temporary city data and scoring
    │   ├── facade/                         # Facades
    │   │   └── CityExplorerFacade          # Coordinates services (planned)
    │   │   provision/                      # privision-related interfaces
    │   │   └── IObservationProvider.h      # Interface for retrieving observations
    │   └── scoring/                        # Scoring-related logic
    │       └── ScoringService              # Calculates real-data scores (planned)
    │
    ├── domain/                             # Shared data models
    │   ├── Catalogue.h                     # Available cities and metrics
    │   ├── Ids.h                           # City, category, metric and year IDs
    │   ├── City.h                          # City information
    │   ├── Observation.h                   # Metric values for cities and years
    │   ├── Scoring.h                       # Priorities and scoring results
    │   └── ...                             # Other shared models
    │
    └── data_layer/                         # Data ingestion, retrieval and caching
        ├── storage/                        # Data caching
        │   └── ObservationCache.*          # Stores observations and failures
        ├── provision/                      # Data provisioning
        │   └── ObservationProvider.*       # Reads data from cache (in progress)
        └── ingestion/                      # Data ingestion
            ├── ObservationIngestor.*       # Coordinates data import (in progress)
            ├── IObservationWriter.h        # Interface for storing imported data
            └── adapters/                   # External source adapters (planned)
                ├── CurlClient.*            # Curl logic used for fetching data
                ├── EurostatAdapter.*       # Adapter for fetching data from the Eurostat API
                ├── WorldBankAdapter.*      # Adapter for fetching data from the WorldBank API
                └── ...                     # Other adapters (planned)
```

### Directory Responsibilities

| Directory        | Responsibility                                                              |
| ---------------- | --------------------------------------------------------------------------- |
| `http_layer/`    | HTTP endpoints, request handling, and JSON responses.                       |
| `service_layer/` | Business logic, scoring, and coordination.                                  |
| `domain/`        | Shared data structures, identifiers, and models.                            |
| `data_layer/`    | Observation caching, retrieval, ingestion and external data source adapters |
| `tests/`         | Automated tests (planned).                                                  |

### Development Status

- **Implemented:** HTTP server, dummy city data, weighted scoring API, and observation cache structures.
- **In progress:** Observation retrieval, ingestion, and their integration as well as external source adapters.
- **Planned:** Real-data scoring service and facade integration.

The goal is to replace temporary dummy data with real observations while keeping the frontend API contract stable.
