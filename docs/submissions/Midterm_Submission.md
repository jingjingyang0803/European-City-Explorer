# European City Explorer (team four) – Midterm Submission and Updated Design

> Note: Sections which are marked as "unchanged" refer to the [prototype submission](./Prototype_Submission.md) to avoid duplication.

## Table of contents

1. [Overview and use case of the application](#1-overview-and-use-case-of-the-application)
2. [Technologies](#2-technologies)
3. [Implementation status](#3-implementation-status)
4. [Architecture](#4-architecture)
5. [Changes and design decisions](#5-changes-and-design-decisions)
6. [Self-evaluation](#6-self-evaluation)
7. [Division of labour](#7-division-of-labour)
8. [Use of AI tools](#8-use-of-ai-tools)

## 1. Overview and use case of the application

Unchanged from the prototype submission: European City Explorer ranks European capitals according to each user's preferences. Users rate the importance (1 to 5) of predefined categories. The application retrieves data from external sources and calculates category scores and an overall score (1 to 100) for each city. The results are presented via an interactive map of Europe and a city ranking chart.

## 2. Technologies

The technologies are unchanged from the prototype submission. The table shows where and why they are used.

| Area     | Technology                    | Used for                                                                    | Reason                                                                                            |
| -------- | ----------------------------- | --------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------- |
| Frontend | React 19                      | UI components                                                               | Component-based UI that maps well to the Figma prototype; team members already had experience     |
| Frontend | Vite                          | Development server and build                                                | Fast start and hot reload; minimal configuration                                                  |
| Frontend | React Router                  | Routing between views                                                       | Standard routing solution for React                                                               |
| Frontend | Mantine                       | Pre-built UI components                                                     | Saves effort for standard components so that time goes into the application logic                 |
| Frontend | Recharts (via Mantine charts) | Ranking chart and pie chart of the priorities                               | Integrated in Mantine, so it matches the component styling without extra setup                    |
| Frontend | react-simple-maps             | Interactive map of Europe                                                   | Lightweight map component that is sufficient for showing capitals; no full mapping library needed |
| Frontend | Phosphor Icons                | Icons                                                                       | Consistent icon set                                                                               |
| Frontend | ESLint, Prettier              | Static code analysis and formatting                                         | Consistent code style and early error detection in a team                                         |
| Frontend | Node.js                       | Runtime                                                                     | Required by Vite                                                                                  |
| Backend  | C++17                         | All backend logic                                                           | Required by the task description (core functionality in C++); C++17 provides the needed features  |
| Backend  | CMake                         | Build system                                                                | De facto standard for C++; simplifies dependency handling and building on the TA’s machine        |
| Backend  | cpp-httplib                   | HTTP server for the REST API (Routes)                                       | Header-only and easy to integrate; sufficient for a few local endpoints                           |
| Backend  | libcurl                       | Requests to the external APIs (source adapters)                             | Widely used and well documented HTTP client for C++                                               |
| Backend  | nlohmann/json                 | Parsing API responses (adapters) and JSON output/input (Routes & Catalogue) | Intuitive API and wide adoption; avoids hand-written parsing                                      |
| Backend  | C++ STL (incl. `std::async`)  | In-memory data processing, cache (maps), parallel loading                   | No extra dependency needed; cache and parallel startup need only standard features                |
| Backend  | Catch2                        | Unit testing                                                                | Simple syntax and easy CMake integration                                                          |
| Design   | Figma                         | UI prototype                                                                | Fast iteration on the design before implementation; shared work in the team                       |

## 3. Implementation status

The frontend implementation was continued and now retrieves dummy data from the backend instead of local static data. Instructions on how to run the application can be found in the [README file](../../README.md).

The following table summarises an Excel sheet the group used for tracking the implementation. "Merge pending" means that the code exists on a separate branch that has not been merged into main yet.

| Area          | Components                                                                                                                                                      | Status                                             |
| ------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------- |
| Domain types  | `City`, `Metric`, `Observation`, `Selection`, `FetchResult`, `SourceFailure`, `CityDetails`, `Catalogue`, `CityID`, `MetricID`, `Category`, `Year`, `Catalogue` | Declared and commented                             |
| Domain types  | `ScoreResult`, `CityScore`, `Priorities`                                                                                                                        | Implementation in progress                         |
| Data layer    | `IObservationWriter`, `ISourceAdapter`                                                                                                                          | Declared and commented                             |
| Data layer    | `ObservationCache`, `ObservationProvider`                                                                                                                       | Declared and commented, implementation in progress |
| Data layer    | `ObservationIngestor`                                                                                                                                           | Declared and commented, implementation in progress |
| Data layer    | `EurostatAdapter`, `WorldBankAdapter`, `OverpassAdapter`                                                                                                        | Implementation in progress                         |
| Data layer    | `OpenMeteoAdapter`                                                                                                                                              | Not started                                        |
| Service layer | `IObservationProvider`                                                                                                                                          | Declared and commented                             |
| Service layer | `CityExplorerFacade`, `ScoringService`                                                                                                                          | Not started                                        |
| HTTP layer    | `Routes`, `Main`                                                                                                                                                | Dummy implementation                               |

## 4. Architecture

### 4.1 Overall structure and class diagrams

The application consists of a React frontend and a C++ backend with three layers (unchanged from the prototype submission):

- HTTP layer: routes, input validation and JSON conversion. List endpoints (cities, metrics, categories) are served directly from the const `Catalogue`.
- Service layer: `CityExplorerFacade` is the single entry point to the logic. It owns the use cases `computeScores` and `getCityDetails` and coordinates the `ScoringService` and the `IObservationProvider`.
- Data layer: `ObservationIngestor` fetches data through the source adapters and writes it via `IObservationWriter` into the `ObservationCache`. `ObservationProvider` reads the cache and implements `IObservationProvider`.

Looking at these layers, dependencies point downwards only, with the deliberate exception of dependency inversion via `IObservationProvider`, which is owned by the service layer. With this approach an upper layer never directly depends on the technological details of a lower layer, allowing an easy replacement and mocking for tests. All layers communicate based on a set of shared domain types, shown in the second diagram.

**Layers:**

```mermaid
classDiagram
    class Main {
        - cityExplorer: CityExplorerFacade
        - routes: Routes
        - ingestor: ObservationIngestor
        - cache: ObservationCache
        - catalogue: const Catalogue
        + main() int
    }

    namespace HTTP_layer {
        class Routes {
            - catalogue_: const Catalogue&
            + registerEndpoints() void
        }
    }

    namespace Service_layer {
        class CityExplorerFacade {
            - catalogue_: const Catalogue&
            + computeScores(priorities, cityIds) ScoreResult
            + getCityDetails(cityId) CityDetails
        }

        class ScoringService {
            + score(observations, metrics, priorities) vector~CityScore~
        }

        class IObservationProvider {
            <<abstract>>
            + getObservations(selection : const Selection&) FetchResult
        }
    }

    namespace Data_layer {

        class ObservationProvider {
            - cache_ : const ObservationCache&
            + getObservations(selection : const Selection&) FetchResult

        }
        class ObservationIngestor {
            - writer_ : IObservationWriter&
            - adapters_ : vector~unique_ptr~ISourceAdapter~~
            + ingest(const Selection&) void
        }

        class IObservationWriter {
            <<abstract>>
            + store(observations : vector<Observation>) void
            + recordFailures(failures : vector<SourceFailure>) void
        }

        class ObservationCache {
            - failures_:vector~SourceFailure~
            - data: map~MetricId map~CityID Map~Year Observation~~~
            + lookup(cityId, metricId, year) Observation
            + store(observations : vector<Observation>) void
            + recordFailures(failures : vector<SourceFailure>) void
        }

        class ISourceAdapter {
            <<abstract>>
            + source() Source
            + fetch(selection) FetchResult
        }

        class EurostatAdapter {
            + fetch(selection) FetchResult
        }

        class OpenMeteoAdapter {
            +fetch(selection) FetchResult
        }

        class OverpassAdapter {
            + fetch(selection) FetchResult
        }
    }

    Main ..> Routes : creates
    Main ..> CityExplorerFacade : creates
    Main ..> ObservationIngestor : creates
    Main ..> ObservationCache : creates

    Routes --> CityExplorerFacade
    CityExplorerFacade --> ScoringService
    CityExplorerFacade --> IObservationProvider

    IObservationProvider <|.. ObservationProvider
    ObservationProvider --> ObservationCache
    IObservationWriter <|.. ObservationCache
    ObservationIngestor *-- ISourceAdapter
    ObservationIngestor --> IObservationWriter

    ISourceAdapter <|.. EurostatAdapter
    ISourceAdapter <|.. OpenMeteoAdapter
    ISourceAdapter <|.. OverpassAdapter
```

**Domain types:**

```mermaid
classDiagram
    class CityId {
        <<enumeration>>
        HELSINKI: 1
        BERLIN: 2
        ..
    }
    class MetricId {
        <<enumeration>>
        EMPLOYMENT_RATE: 1
        CRIME_RATE: 2
        ..

    }
    class City {
        <<struct>>
        + id: CityId
        + name: string
        + countryCode: string
        + latitude: double
        + longitude: double
        + boundingBox
        + eurostatCode: string
    }

    class Catalogue {
        <<struct>>
        + cities: const vector~City~
        + metrics: const vector~Metric~
        + findCity(catalgue: Catalogue&, id: CityId) const City *city_ptr
        + findMetric(catalgue: Catalogue&, id: CityId) const Metric *met_ptr
        + fullSelection(catalogue) const Catalogue *catalogue
    }

    class Category {
        <<enumeration>>
        Housing: 1
        LabourMarket: 2
        Climate: 3
        Infrastructure: 4
        Education: 5
    }

    class Metric {
        <<struct>>
        + id: MetricId
        + category: Category
        + name: string
        + unit: string
        + higherIsBetter: bool
        + source: string
    }

    class Observation {
        <<struct>>
        + cityId: CityId
        + metricId: MetricId
        + year: Year
        + value: double
    }

    class Selection {
        <<struct>>
        + cities: vector~CityId~
        + metrics: vector~MetricId~
        + years: vector~Year~
    }

    class SourceFailure {
        <<struct>>
        + source: string
        + message: string
    }

    class FetchResult {
        <<struct>>
        + observations: vector~Observation~
        + failures: vector~SourceFailure~
    }

    class Priorities {
        <<struct>>
        + weights: map~Category, int~
    }

    class CityScore {
        <<struct>>
        + cityId: CityId
        + categoryScores
        + overallScore: optional~double~
    }

    class ScoreResult {
        <<struct>>
        + scores: vector~CityScore~
        + ranking: vector~int~
        + referenceYear: Year
    }

    class CityDetails {
        <<struct>>
        + city: City
        + referenceYear: vector~Year~
        + years_data: vector~FetchResult~
        + missingMetrics: vector~MetricId~
    }

    Metric --> Category
    Priorities --> Category
    Selection o-- CityId
    Selection o-- MetricId
    FetchResult o-- Observation
    FetchResult o-- SourceFailure
    CityScore --> Category
    ScoreResult o-- CityScore
    CityDetails o-- City
    CityDetails o-- Observation
    Catalogue o-- City
    Catalogue o-- Metric
```

### 4.2 Components and responsibilities

| Layer               | Component                       | Responsibility                                                                                                                                                 |
| ------------------- | ------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Frontend            | UI components                   | Unchanged: Takes priority input and renders ranking, map and comparison view (incl. potential data limitations)                                                |
| Frontend            | Backend API client              | Unchanged: Calls the backend and maps responses to UI models                                                                                                   |
| Application         | `Main`                          | Composition root; creates and wires all components and loads all data before the server starts listening                                                       |
| HTTP layer          | `Routes`                        | Defines routes, validates incoming requests, converts between JSON and internal types and serves list endpoints from the `Catalogue`                           |
| Service layer       | `CityExplorerFacade`            | Single entry point to the logic. Validates, resolves cities, reads observations, decides coverage, calls scoring and assembles the result. Const and stateless |
| Service layer       | `ScoringService`                | Normalises values and computes category and overall scores from usable metrics only                                                                            |
| Service layer       | `IObservationProvider`          | Interface through which the facade requests observations; owned by the service layer                                                                           |
| Data layer          | `ObservationProvider`           | Implements `IObservationProvider`; reads the cache through a const reference and decides what a query means (keys, gaps, attached failures)                    |
| Data layer          | `ObservationCache`              | Holds observations and source failures in RAM; offers `lookup` (read side) and `store`/`recordFailures` (write side)                                           |
| Data layer          | `IObservationWriter`            | Write interface of the cache used by the ingestor                                                                                                              |
| Data layer          | `ObservationIngestor`           | Owns the source adapters, runs them in parallel at startup and writes results and failures through `IObservationWriter`                                        |
| Data layer          | Source adapters                 | Build requests, parse responses, map city identifiers and transform data into `Observation` (one adapter per external API)                                     |
| Domain types        | `Catalogue`                     | Read-only lists of cities and metrics; built once before startup                                                                                               |
| Domain types        | Other types                     | Shared data structures without invariants                                                                                                                      |
| Configuration files | `cities.json` and `metric.json` | JSON files from which cities are metrics are loaded into the catalogue                                                                                         |

#### Frontend data flow

React components access backend data through `CityDataContext`, which uses the API client to fetch data. When users apply their preferences, the selected weights are sent as API parameters, and the returned scores update the map, rankings, and comparison view.

### 4.3 Boundaries and interfaces

| Interface              | Demanded by           | Supplied by                  | Purpose                                                        |
| ---------------------- | --------------------- | ---------------------------- | -------------------------------------------------------------- |
| REST API (JSON)        | Frontend              | `Routes`                     | Unchanged from the prototype submission                        |
| `CityExplorerFacade`   | `Routes`              | Service layer                | `computeScores(priorities, cityIds)`, `getCityDetails(cityId)` |
| `IObservationProvider` | `CityExplorerFacade`  | `ObservationProvider`        | Read access to observations for a `Selection`                  |
| `IObservationWriter`   | `ObservationIngestor` | `ObservationCache`           | Write access for observations and source failures              |
| `ISourceAdapter`       | `ObservationIngestor` | One adapter per external API | `source()` and `fetch(selection)`                              |

### 4.4 Data acquisition

In contrast to the prototype submission, the eager approach was chosen: all cities, metrics and years are fetched before the server starts listening. The cache lives only in RAM and is empty after a restart.

- The ingestor runs the sources in parallel. The calling thread joins them and performs all writes. Startup takes as long as the slowest source.
- An adapter exception is caught in the ingestor and recorded as `SourceFailure`. The other sources still load.
- It is still to be decided whether the server refuses to start if every source fails.

### 4.5 Data handling and scoring

Reference years and missing data were still open in the prototype submission. Now the following applies:

- A metric is used for scoring only if all selected cities have a value for a common year, or at least two years per city are available so that the missing year can be interpolated. Otherwise, the metric is excluded and reported as `SourceFailed`, `NoData` or `IncompleteCoverage`.
- The `CityExplorerFacade` decides which metrics are usable, since it sees both observations and failures. The `ScoringService` only receives usable metrics.
- The scoring normalisation is unchanged. The category score is the mean of its usable metrics. The overall score is the weighted mean of the usable categories using the priorities as weights (renormalised over these categories). It is empty only if no category is usable.

### 4.6 Interaction

Startup:

```mermaid
sequenceDiagram
    participant M as Main
    participant I as ObservationIngestor
    participant A as Source adapters
    participant X as External APIs
    participant C as ObservationCache

    M->>I: ingest(fullSelection)
    par one task per adapter
        I->>A: fetch(selection)
        A->>X: HTTPS requests
        X-->>A: raw responses
        A-->>I: FetchResult
    end
    I->>C: store(observations)
    I->>C: recordFailures(failures)
    M->>M: start listening
```

Request:

```mermaid
sequenceDiagram
    actor U as User
    participant FE as Frontend
    participant R as Routes
    participant F as CityExplorerFacade
    participant P as ObservationProvider
    participant C as ObservationCache
    participant S as ScoringService

    U->>FE: set priorities
    FE->>R: GET /api/scores
    R->>F: computeScores(priorities, cityIds)
    F->>P: getObservations(selection)
    P->>C: lookup
    C-->>P: observations and failures
    P-->>F: FetchResult
    F->>F: decide usable metrics
    F->>S: score(usable observations, metrics, priorities)
    S-->>F: category and overall scores
    F-->>R: ScoreResult
    R-->>FE: JSON
    FE-->>U: ranking, map and charts
```

### 4.7 Concurrency

`cpp-httplib` handles requests on a thread pool. All objects shared between request threads are immutable after the startup. The catalogue and cache are only read, and provider, scoring service and facade hold only const references or no state. All writes finish before the server starts listening, so no locks are needed. This invariant is documented on the cache. If mutable state is added later (e.g. reloading while serving), the lock belongs inside that component (e.g. a `shared_mutex` in the cache).

The thread pool configuration has not been finalized yet, but for now the group assumes that one worker is enough. A benchmark run by one team member and manual tests showed no problems. Given these results, the fact that the application will only be used locally by one person at a time, and the limited scope of the project, the group does not see a need for further tuning at this stage and will adapt the configuration if necessary.

### 4.8 Resilience to errors

Unchanged from prototype submission: Missing data and failing sources must not break the results. Failures are recorded per source, excluded metrics are reported with a reason and marked in the UI. The exact error format between backend and frontend is defined with the HTTP layer implementation.

## 5. Changes and design decisions

### 5.1 Changes since the prototype submission and their reasons

| Area                      | Prototype submission                        | Midterm submission                                                                                             | Reason                                                                                                                                                                       |
| ------------------------- | ------------------------------------------- | -------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Catalogue                 | `CatalogueService` class                    | `Catalogue` struct, passed as `const&`, with lookup functions                                                  | The service only forwarded getters and hid no decision. A const struct is less code and safe to read from any thread. Tests can pass a small catalogue                       |
| Data layer                | `MetricProvider` owned adapters and cache   | Split into `ObservationCache`, `ObservationIngestor` and `ObservationProvider` (also renamed from `Metric...`) | Ingestion (sources, timeouts) and reading (what a query means) change for different reasons (validation single responsibility principle)                                     |
| Cache ownership           | Cache inside the provider                   | `Main` creates the cache; ingestor and provider only refer to it                                               | The cache outlives the ingestor and is shared by writer and reader without coupling them                                                                                     |
| Interfaces                | `IMetricProvider`, `ISourceAdapter`         | `IObservationProvider`, `ISourceAdapter` and new `IObservationWriter`                                          | Interfaces only at layer boundaries or with several implementations. The writer interface decouples the ingestor from the concrete cache                                     |
| Data acquisition          | Lazy and eager approach under consideration | Eager loading at startup                                                                                       | Requests become pure reads and no locks are needed. Lazy filling and loading while serving were rejected due to additional overhead and complexity                           |
| Domain types              | Plain ids, one reference `year`             | Structs; `CityID`, `MetricID` enums and `Year` type; `Selection` carries several years; `CityDetails` extended | Structs carry data without invariants. Several years are needed for the reference year policy.                                                                               |
| Missing data and coverage | Rules open                                  | Fixed rule with reported exclusion reasons (section 4.5)                                                       | Scoring cities on different inputs would make the ranking meaningless. A coverage threshold was rejected, since it adds assumptions that would have to be explained to users |
| Facade and routes         | Facade forwarded catalogue data             | Facade offers only `computeScores` and `getCityDetails`; `Routes` serves list endpoints from the catalogue     | No forwarding methods. Scores depend on the whole selection and the coverage rule, details are raw values of one city, so one function would have to apply two gap rules     |
| Source adapters           | Eurostat, Open-Meteo, Overpass              | Additional `WorldBankAdapter`; `ISourceAdapter` also exposes `source()`                                        | World Bank data is needed for country-level metrics; the ingestor needs to identify the source of a failure                                                                  |
| Concurrency               | Not discussed                               | Immutable after startup (section 4.7)                                                                          | Removes the need for locks                                                                                                                                                   |
| Frontend                  | React implementation with local static data | Implementation continued; data retrieved from the backend (currently dummy data)                               | Backend integration started                                                                                                                                                  |

### 5.2 SOLID mapping

| Principle             | How the design meets it                                                                                                                                                                                                                              |
| --------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Single responsibility | `Catalogue` (the data), `ObservationCache` (storage layout), `ObservationIngestor` (sources and loading), `ObservationProvider` (what a query means), `ScoringService` (the math), `CityExplorerFacade` (use-case orchestration), `Routes` (HTTP)    |
| Open/closed           | A new data source is a new adapter class, a `Source` enumerator and catalogue rows. Ingestor, provider, cache and scoring do not change. A new endpoint is a new facade method and result type                                                       |
| Liskov substitution   | Every `ISourceAdapter` honours one contract (`fetch` returns a `FetchResult`; failures are reported as data or caught and converted by the ingestor), so real adapters and test fakes are interchangeable. The same holds for `IObservationProvider` |
| Interface segregation | The facade sees one read method, the provider sees only the const read half of the cache, and adapters expose two methods                                                                                                                            |
| Dependency inversion  | The service layer owns `IObservationProvider` and the data layer implements it. Adapters isolate the volatile external APIs. Constant data is depended on directly, because nothing about it is volatile                                             |

### 5.3 Tradeoffs and limitations

| Limitation                            | Consequence                                      | Mitigation                                                               |
| ------------------------------------- | ------------------------------------------------ | ------------------------------------------------------------------------ |
| Startup time is set by slowest source | Server unavailable until loading ends            | Parallel fetch, per-adapter timeouts, progress logging                   |
| A source fails at startup             | Its metrics are missing until restart            | Failures recorded and shown, excluded metrics reported, restart to retry |
| Scores depend on the selected set     | Adding a city can change other cities' scores    | Recompute on every change and show the metrics used                      |
| Year window is an enum                | Needs an edit and rebuild when it moves          | Single header, tests iterate over the list of years                      |
| `ObservationProvider` is thin         | An extra class that currently holds a short loop | Separates reasons to change and hosts later query rules                  |

## 6. Self-evaluation

### 6.1 Process

After receiving the feedback of the TA on the prototype submission, we first resolved the remaining open questions, in particular the loading strategy (eager loading). We then adapted the architecture accordingly (section 5.1) and only afterwards started the implementation. This order worked well, since the implementation then started from a design in which responsibilities, interfaces and data flow were already clear.

### 6.2 Adherence to the original design

The structure from the prototype submission (three layers, facade as single entry point, adapters per source, interface owned by the service layer) was kept. Most changes in section 5.1 were made before the implementation started, as refinements after the TA feedback. During the implementation, it was mostly the domain models that had to be changed (e.g. `Year` type, `CityID` and `MetricID` enums, years in `Selection` and the extended `CityDetails`). No change of the layers or interfaces between them was necessary so far.

### 6.3 Implementation based on the plan

The intensive design work in the prototype phase made the implementation considerably easier and mostly problem-free. We were able to declare the domain types and interfaces directly from the design, and the adapters could be implemented independently of each other against `ISourceAdapter`. The current status can be viewed in Section 3.

### 6.4 Design and quality

- Testability: interfaces at layer boundaries allow fakes for tests, `ScoringService` is a pure function and the facade is stateless. Note that this could not be verified in practice yet, since no unit tests exist at the moment.
- Changeability: the domain model changes during implementation were small and local, which indicates that the layers are decoupled. New sources only require a new adapter, `Source` value and catalogue rows.
- Safety: immutability after startup removes the need for locks, and const references enforce the read/write boundary at compile time.
- Understandability: each class has a single reason to change (section 5.2). The thin `ObservationProvider` is the main compromise (section 5.3).

### 6.5 Anticipated changes and remaining features

The remaining features (ingestor, facade, scoring, routes, remaining adapter and the connection to the frontend) build on interfaces that are already declared, so we expect the design to support them well. The largest uncertainty is in the parts not implemented yet, especially the facade, since the coverage decision and the assembly of results have not been tried in practice. Anticipated (potential) changes:

- Thread pool configuration (section 4.7) and the policy if all sources fail at startup (section 4.4).
- The coverage rule (section 4.5) may be relaxed by a threshold if too many metrics are excluded.
- The error format between backend and frontend is defined with the HTTP layer.

## 7. Division of labour

| Member            | Completed contributions: Prototype phase                                                                                                                                                                                                                                                                                                         | Completed contributions: Midterm phase                                                                                                                                                                                                                                                                                                                                                                                                                                                           | Future contributions                                                                                                                                                                                                                                                                              |
| ----------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Daniel Albu       | <ul><li>Topic discussion participation</li><li>API research</li><li>Extensive backend design collaboration</li><li>Backend structure planning</li><li>Meeting notes and data organisation</li><li>Contribution to prototype submission</li></ul>                                                                                                 | <ul><li>Class diagram iteration</li><li>Defined and implemented Cache</li><li>Defined and implemented Provider and Writer for reading/writing to cache</li><li>Defined and implemented Ingestor</li><li>Contributed to Domain definitions</li><li>Created project management tool for team to track completion</li><li>Contribution to midterm submission</li></ul>                                                                                                                              | <ul><li>Testing data storage structure</li><li>Testing reading/writing to cache</li><li>Contributing to scoring calculations as needed</li><li>System testing collaboration</li></ul>                                                                                                             |
| Jan Felix Fuchs   | <ul><li>Topic discussion participation</li><li>Repository setup and first frontend implementation</li><li>Suggestions for UI improvements</li><li>Backend design collaboration</li><li>Significant documentation and diagrams for prototype submission</li><li>Backend structure planning</li><li>Contribution to prototype submission</li></ul> | <ul><li>Participated in Domain definitions</li><li>Refactoring of repository structure</li><li>Implementation of catalogue using JSON configuration files for cities and metrics instead of hardcoding them</li><li>Implementation of preliminary copy-based ObservationIngestor</li><li>Merging together existing implementations for the presented submission</li><li>Implementation of Curl client, WorldBankAdapter and EurostatAdapter</li><li>Contribution to midterm submission</li></ul> | <ul><li>Implementation of remaining adapters</li><li>System testing collaboration</li><li>Future React implementations, as addition to Jingjings future contributions</li><li>Further support in implementation or refactoring where needed</li></ul>                                             |
| Jingjing Yang     | <ul><li>Topic discussion participation</li><li>Prototype design in Figma</li><li>Continued React frontend implementation</li><li>Common discussion on backend structure</li><li>Contribution to prototype submission</li></ul>                                                                                                                   | <ul><li>Implemented dummy backend service and API endpoints</li><li>Integrated frontend with dummy backend service</li><li>Implemented comparison page in frontend</li><li>Contribution to midterm submission</li></ul>                                                                                                                                                                                                                                                                          | <ul><li>Future React implementations, e.g. comparison page, sorting order</li><li>Implementation of API contracts between frontend and backend</li><li>HTTP layer implementation</li><li>Unit testing</li></ul>                                                                                   |
| Miquel Agudo Juan | <ul><li>Topic discussion participation</li><li>Contribution to prototype design in Figma</li><li>API research</li><li>API testing</li><li>Research on process-blocking behaviour and potential problems</li><li>Common discussion on backend structure</li><li>Contribution to prototype submission</li></ul>                                    | <ul><li>Analyzed API data availability across sources to select the optimal 23 cities and 29 metrics</li><li>Designed OverpassAdapter to fetch infrastructure data</li><li>Participated in Domain definitions</li><li>Contribution to midterm submission</li></ul>                                                                                                                                                                                                                               | <ul><li>Participating in backend testing and validation of data fetching functions</li><li>Participating in handling missing metrics scenarios</li><li>Assisting with backend-frontend API integration and testing</li><li>Support in data normalization logic for scoring calculations</li></ul> |

Generally speaking, the team members' contributions during the midterm phase were aligned with the planned contributions at the end of the prototype phase. The main difference was that testing has only taken place manually so far. No unit test have been written yet. Unchanged from the previous submission the documentation, code reviews and testing are shared responsibilities.

## 8. Use of AI tools

| Phase     | Member            | Area                  | Tool              | How it was used                                                                             |
| --------- | ----------------- | --------------------- | ----------------- | ------------------------------------------------------------------------------------------- |
| Prototype | Jingjing Yang     | Frontend development  | ChatGPT 6 (Web)   | Assisted with React implementation                                                          |
| Prototype | Daniel Albu       | Backend development   | ChatGPT 6 (Web)   | Learning more about interface design                                                        |
| Prototype | Daniel Albu       | Backend development   | ChatGPT 6 (Web)   | Design pattern usage and implementation guidance                                            |
| Prototype | Miquel Agudo Juan | Backend development   | Gemini (Web)      | API testing                                                                                 |
| Prototype | Miquel Agudo Juan | Backend development   | Gemini (Web)      | Learning about C++ libraries                                                                |
| Prototype | Jan Felix Fuchs   | Idea brainstorming    | Claude (Desktop)  | Evaluated initial topic ideas for feasibility and project requirements after own assessment |
| Prototype | Jan Felix Fuchs   | Document creation     | Claude (Desktop)  | Language refinement on submission document                                                  |
| Midterm   | Jingjing Yang     | dummy backend service | ChatGPT 6 (Web)   | API integration guidance and debugging                                                      |
| Midterm   | Daniel Albu       | Backend development   | Claude Sonnet 5.5 | Learning about httplib/HTTP communication intricacies                                       |
| Midterm   | Miquel Agudo Juan | Data research         | Gemini (Web)      | Guidance in writing the script to analyze API coverage                                      |
| Midterm   | Jan Felix Fuchs   | Backend development   | Claude (Desktop)  | Supported the implementation of the WorldBank- and EurostatAdapter                          |
| Midterm   | Jan Felix Fuchs   | Backend development   | Claude (Desktop)  | Debugging (e.g. linker errors)                                                              |
