# European City Explorer – Backend

The backend is written in C++ and provides city information and scores to the frontend.

It is being extended to retrieve, store, and process real city data from external sources.

For the overall project, see the [root README](../README.md).

## Technologies

- **C++17** – Backend implementation
- **CMake 3.20+** – Build system
- **cpp-httplib** – HTTP server and API routes
- **nlohmann/json** – JSON handling
- **CMake FetchContent** – Dependency management

## Run Locally

### Prerequisites

- C++17-compatible compiler
- CMake 3.20 or later
- Node.js and npm (for npm scripts)
- Internet connection for the first dependency download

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
- `culture_tourism`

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
    end

    External["External Data Sources (planned)"]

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
├── CMakeLists.txt                 # Build configuration and dependencies
├── README.md
└── src/
    ├── main.cpp                   # Starts the HTTP server
    │
    ├── routes/                    # HTTP API layer
    │   ├── CityRoutes.*           # Handles requests and JSON responses
    │   └── ApiNames.h             # Maps domain enums to API keys
    │
    ├── services/                  # Business logic layer
    │   ├── DummyCityService.*     # Temporary city data and scoring
    │   ├── IObservationProvider.h # Interface for retrieving observations
    │   ├── CityExplorerFacade     # Coordinates services (planned)
    │   └── ScoringService         # Calculates real-data scores (planned)
    │
    ├── domain/                    # Shared data models
    │   ├── Catalogue.h            # Available cities and metrics
    │   ├── Ids.h                  # City, category, metric and year IDs
    │   ├── City.h                 # City information
    │   ├── Observation.h          # Metric values for cities and years
    │   ├── Scoring.h              # Priorities and scoring results
    │   └── ...                    # Other shared models
    │
    ├── storage/                   # Data ingestion, retrieval and caching
    │   ├── ObservationCache.*     # Stores observations and failures
    │   ├── ObservationProvider.*  # Reads data from cache (in progress)
    │   ├── ObservationIngestor.*  # Coordinates data import (in progress)
    │   ├── ISourceAdapter.h       # Interface for external data sources
    │   └── IObservationWriter.h   # Interface for storing imported data
    │
    └── api_clients/              # External source adapters (planned)
```

### Directory Responsibilities

| Directory      | Responsibility                                        |
| -------------- | ----------------------------------------------------- |
| `routes/`      | HTTP endpoints, request handling, and JSON responses. |
| `services/`    | Business logic, scoring, and coordination.            |
| `domain/`      | Shared data structures, identifiers, and models.      |
| `storage/`     | Observation caching, retrieval, and ingestion.        |
| `api_clients/` | External data source adapters (planned).              |
| `tests/`       | Automated tests (planned).                            |

### Development Status

- **Implemented:** HTTP server, dummy city data, weighted scoring API, and observation cache structures.
- **In progress:** Observation retrieval, ingestion, and their integration.
- **Planned:** Real-data scoring service, facade integration, and external source adapters.

The goal is to replace temporary dummy data with real observations while keeping the frontend API contract stable.
