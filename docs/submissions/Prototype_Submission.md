# European City Explorer (team four) – Prototype Submission and Initial Design

## 1. Overview and use case

European City Explorer ranks European capitals according to each user's preferences, identifying the cities that best match their priorities. Users assign an importance rating from 1 to 5 to each predefined category, such as housing and the labour market. Based on these preferences, the application retrieves relevant data from external sources and calculates a score from 1 to 100 for each category, along with an overall score representing how well each city matches the user's priorities. The initial version covers approximately 20 European capitals and presents the results through an interactive map of Europe and a city ranking chart.

## 2. Prototype

The group has created both a Figma prototype and a first React implementation following this prototype. The backend is not implemented yet, which is why the React prototype currently works with local, static data and computes scores as simple weighted averages.

Note that there are some differences between the prototype and the first React implementation. For example, the prototype uses priorities from zero to four, but the React implementation uses values from one to five. Additionally, the implementation uses slider components for the priority input while the prototype does not and the small ranking chart in the right sidebar was replaced by a pie chart illustrating the set priorities.

All Figma-related files and descriptions can be found in this [directory](../figma). The directory includes the Figma file, which can be imported into Figma to view the prototype, a PDF file containing screenshots of the prototype and a markdown file with notes related to the prototype. Alternatively, the prototype can be viewed from [this link](https://www.figma.com/design/CVTsL2UCG9po8bLT9IgslN/European-City-Explorer-?node-id=0-1&t=QmFEfK9iLQdtERxi-1), which opens the Figma web interface (requires a Figma account).

Instructions on how to run the application to inspect the current state of the frontend can be found in the [README file](../../README.md) inside the root directory.

## 3. Data sources and data handling

### 3.1 Candidate sources

| Source                   | Category                              | Example metrics                                             | Level                     | Notes                                                                                                                                      |
| ------------------------ | ------------------------------------- | ----------------------------------------------------------- | ------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------ |
| Eurostat City Statistics | Housing, labour market and population | Monthly rent, unemployment rate and population density      | City                      | Needs Eurostat city codes; coverage and latest year differ by city and indicator                                                           |
| Open-Meteo               | Climate and air quality               | Daily mean temperature, precipitation and sunshine duration | City (coordinate based)   | Needs city coordinates; archive covers full years                                                                                          |
| OpenStreetMap / Overpass | Infrastructure and amenities          | Hospitals, parks and transit stops per km²                  | City (bounding box based) | Longer waiting times; requires caching                                                                                                     |
| World Bank               | Macroeconomics                        | GDP per capita and life expectancy                          | Country                   | Provided data is country-wide                                                                                                              |
| OpenAlex                 | Education and science                 | Number of universities per city                             | City                      | Response includes non-academic institutions; requires filtering                                                                            |
| Nominatim                | Supporting (geocoding)                | Coordinates and bounding box                                | City                      | Strict usage policy identifying user and potentially limiting access; only used once to build the city registry, not used per user request |

### 3.2 City identification across APIs

When fetching data from independent APIs, the backend must account for differences in how each source identifies cities (e.g. using Eurostat city codes, geographic coordinates, or city names) and structures its data. To address this, the backend maintains city and metric catalogues in a static configuration file, defining the canonical identifiers, naming conventions, and structure used internally by the application. A dedicated adapter for each external source transforms and normalises the retrieved data into this common format before it is passed to the application's internal data model.

City Structure:

- City name
- Country name and ISO code
- Internal city id
- Eurostat city code
- Coordinates and bounding box (obtained once via Nominatim, then stored)

Metric Structure:

- id
- category
- name
- unit
- direction (defines if the metric should be minimised or maximized)

A the component level, each source adapter then translates the registry entries into the format required by the corresponding API. A new city is added by adding a registry entry.

### 3.3 Reference year policy

The observations ingested from the source APIs may not cover the same years for all cities. Mixing years within one metric might distort comparisons, which is why the following approach is proposed:

- Time-series sources (e.g. Open-Meteo) use a fixed reference period for all cities (e.g. the last complete calendar year), so all cities are directly comparable.
- Statistical sources (e.g. Eurostat and World Bank) use matching year data if possible, or a value interpolated from the slop between two or more other data points. Historical data will be included up to a maximum age of five years. If the metric has insufficient data for a meaningful comparison across cities, the value is treated as missing.
- Snapshot sources (e.g. Overpass) are based on the retrieval time and therefore should be labelled with this time.

For each metric, the reference year should be returned by the API to the frontend to show it in the UI. This suggested approach represents a compromise between ensuring comparability and coverage. The final approach will be decided during the next phase of the project.

### 3.4 Missing data

Missing metric values need to be excluded from the calculations. A category without any value needs to be shown correspondingly and excluded from the overall score. In these cases the user needs to be informed via the UI. The final approach on how to deal with missing data will be decided during the next phase of the project, together with the reference year policy. In both cases a starting point might be to decide on capitals that contain all data required for the agreed categories.

## 4. Scoring

The current prototype uses a simple weighted average calculation for scoring with the possibility to migrate to a more comprehensive calculation once testing has been conducted. In theory, a variety of statistical methods could be applied, but since this is not the core of the project, simpler methods should be sufficient. One approach could be...

1. Normalise each metric across all cities `x = (value - min) / (max - min)` (inverted if lower values are better, e.g. with unemployment). Then scale the result to a value between 1 and 100 `(1 + 99 * x)`.
2. Calculate a category score using the average of the normalised metrics of that category.
3. Calculate the overall score using the weighted average of the category scores, including the user's priorities (1 to 5) as weights.

## 5. Technologies

| Area                 | Technologies                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    |
| -------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Frontend             | <ul><li>React 19</li>Vite (build tool)</li><li>React Router (routing)</li><li>[Mantine](https://www.npmjs.com/package/@mantine/core) (pre-built components)</li><li>[Recharts](https://www.npmjs.com/package/@mantine/charts) (charts; used through Mantine)</li><li>[react-simple-maps](https://www.npmjs.com/package/react-simple-maps) (map component)</li><li>[Phosphor Icons](https://www.npmjs.com/package/@phosphor-icons/react) (icons)</li><li>ESLint (static code analysis)</li><li>Prettier (code formatting)</li><li>Node.js (runtime; required for Vite)</li></ul> |
| Backend              | <ul><li>C++17</li><li>CMake (build tool)</li><li>[cpp-httplib](https://github.com/yhirose/cpp-httplib) (HTTP library)</li><li>[libcurl](https://github.com/curl/curl) (calling external APIS)</li><li>[Catch2](https://github.com/catchorg/Catch2) (unit testing)</li><li>[nlohmann/json](https://github.com/nlohmann/json) (JSON parsing)</li><li>C++ STL (data processing; SQLite as a more advanced solution if needed)</li></ul>                                                                                                                                            |
| Design / prototyping | <ul><li>Figma</li></ul>                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         |

## 6. Architecture

> Note: The application is intended to run locally. The backend is built using CMake and the frontend is started using the Vite dev server. Instructions on how to run the application can be found in the [README.md](../../README.md).

### 6.1 Overall structure

The application consists of a React frontend and a C++ backend:

- The frontend handles input, presentation and visualisation.
- The backend owns the data access, aggregation and scoring. It calls the external APIs, normalises the data and computes the scores.
- The frontend communicates with the backend REST API via a few endpoints (using JSON format).

This overall structure aligns with the requirements of the given task description since the core functionality of the application is kept inside the C++ backend. By decoupling the logic and data access from the UI, testability and extendability are improved (adding a data source only affects the backend).

The backend is organised in three layers:

- HTTP layer: This layer serves as the interface to the frontend. It contains routes, input validation and JSON conversion.

- Service layer: This layer contains the application logic. The `CityExplorerFacade` is its single entry point and coordinates the `CatalogueService` (cities and metric definitions), the `ScoringService` and the access to metric data. Since it hides the logic-related implementation details, the HTTP layer knows only one class and nothing about the parts behind it.

- Data layer: This layer deals with external data while hiding exact API formats and fetching processes from the layers above. Internally, it contains one adapter per external API and uses a RAM cache preventing refetching on every user request.

Looking at these layers, dependencies point downwards only, with the deliberate exception of planned dependency inversion. The service layer defines an interface, `IMetricProvider`, for the data it needs, and the data layer implements it. This way, the logic never depends on the technological details such as API formats, allowing an easy replacement and mocking for tests. All layers communicate based on a set of shared domain types, e.g. `City`, `Metric` and `Observation`.

```mermaid
classDiagram
    class Main {
        +main() int
    }

    namespace HTTP_layer {
        class Routes {
            +registerEndpoints()
        }
    }

    namespace Service_layer {
        class CityExplorerFacade {
            +listCities() vector~City~
            +computeScores(priorities, cityIds) ScoreResult
            +getCityDetails(cityId) CityDetails
        }

        class ScoringService {
            +score(observations, metrics, priorities) vector~CityScore~
        }

        class CatalogueService {
            +cities() vector~City~
            +metrics() vector~Metric~
        }

        class IMetricProvider {
            <<abstract>>
            +getObservations(selection) FetchResult
        }
    }

    namespace Data_layer {
        class MetricProvider {
            -cache MetricCache
            -adapters vector~ISourceAdapter~
            +getObservations(selection) FetchResult
        }

        class MetricCache {
            +lookup(key) optional~Observation~
            +store(observations)
        }

        class ISourceAdapter {
            <<abstract>>
            +fetch(selection) FetchResult
        }

        class EurostatAdapter {
            +fetch(selection) FetchResult
        }

        class OpenMeteoAdapter {
            +fetch(selection) FetchResult
        }

        class OverpassAdapter {
            +fetch(selection) FetchResult
        }
    }

    Main ..> Routes : creates
    Main ..> CityExplorerFacade : creates
    Main ..> MetricProvider : creates

    Routes --> CityExplorerFacade
    CityExplorerFacade --> ScoringService
    CityExplorerFacade --> CatalogueService
    CityExplorerFacade --> IMetricProvider

    IMetricProvider <|.. MetricProvider
    MetricProvider *-- MetricCache
    MetricProvider *-- ISourceAdapter

    ISourceAdapter <|.. EurostatAdapter
    ISourceAdapter <|.. OpenMeteoAdapter
    ISourceAdapter <|.. OverpassAdapter
```

The following shared domain types are currently proposed and are still subject to change.

```mermaid
classDiagram
    directionLR

        class City {
            +id int
            +name string
            +countryCode string
            +latitude double
            +longitude double
            +boundingBox
            +eurostatCode string
        }

        class Category {
            <<enumeration>>
            Housing
            LabourMarket
            Climate
            Infrastructure
            Education
        }

        class Metric {
            +id string
            +category Category
            +name string
            +unit string
            +higherIsBetter bool
            +source string
        }

        class Observation {
            +cityId int
            +metricId string
            +year int
            +value double
        }

        class Selection {
            +cities vector~City~
            +metrics vector~Metric~
            +year int
        }

        class SourceFailure {
            +source string
            +message string
        }

        class FetchResult {
            +observations vector~Observation~
            +failures vector~SourceFailure~
        }

        class Priorities {
            +weights map~Category, int~
        }

        class CityScore {
            +cityId int
            +categoryScores
            +overallScore optional~double~
        }

        class ScoreResult {
            +scores vector~CityScore~
            +ranking vector~int~
            +referenceYear int
        }

        class CityDetails {
            +city City
            +observations vector~Observation~
            +referenceYear int
        }

    Metric --> Category
    Priorities --> Category
    Selection o-- City
    Selection o-- Metric
    FetchResult o-- Observation
    FetchResult o-- SourceFailure
    CityScore --> Category
    ScoreResult o-- CityScore
    CityDetails o-- City
    CityDetails o-- Observation
```

### 6.2 Components and responsibilities

| Layer         | Component          | Responsibility                                                                                                                                                  |
| ------------- | ------------------ | --------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Frontend      | UI components      | Takes priority input and renders ranking, map and comparison view (incl. potential data limitations)                                                            |
| Frontend      | Backend API client | Calls the backend and maps responses to UI models                                                                                                               |
| HTTP layer    | Routes             | Defines routes, validates incoming requests (e.g. priorities between 1 and 5) and converts between JSON and internal types (contains no business logic)         |
| Service layer | CityExplorerFacade | Serves as single entry point to the backend logic and coordinates the scoring, catalogue and metric provider by calling the corresponding Services or Providers |
| Service layer | CatalogueService   | Provides the predefined city list and metric definitions                                                                                                        |
| Service layer | ScoringService     | Normalises values and computes category and overall scores (only operates on observations and does not know where the data comes from)                          |
| Service layer | IMetricProvider    | Defines an interface through which the facade can request observations                                                                                          |
| Data layer    | MetricProvider     | Implements the `IMetricProvider` interface by returning observations from the `MetricCache` or fetching them                                                    |
| Data layer    | MetricCache        | Holds fetched observations in the RAM so that data does not need to be fetched again                                                                            |
| Data layer    | Source adapters    | Builds requests, parses responses, maps `City` identifiers and transforms incoming data into `Observation` (one adapter per external API)                       |
| Shared        | Domain types       | Define the common language of all backend components (e.g. `City`, `Metric` and `Observation`)                                                                  |

### 6.3 Backend REST API

The first draft for the backend API contains the following endpoints. These might change in the future:

| Endpoint                                | Purpose                                                                                                              |
| --------------------------------------- | -------------------------------------------------------------------------------------------------------------------- |
| `GET /api/cities`                       | Gets the list of supported cities (e.g. containing id, name, country, coordinates)                                   |
| `GET /api/categories`                   | Gets a list of supported categories and their metrics (e.g. containing labels and units)                             |
| `GET /api/scores?housing=4&labour=2...` | Takes the priority per category as query parameters and gets the overall score and the category scores for each city |
| `GET /api/cities/{id}`                  | Gets detailed metrics for a single city                                                                              |
| `GET /api/sources`                      | Gets a the list of the used sources                                                                                  |

### 6.4. Data acquisition

It is still open when the backend fetches the external data. Currently, two approaches are being considered. In both cases the fetched data is stored dynamically and the scoring calculations are performed on cached data when requested by the user. In the currently planned deliverable the external data sources are independent of the user's input, since the cities and metrics are predetermined.

| Approach | Description                                          | Advantages                                                          | Disadvantages                                                                                    |
| -------- | ---------------------------------------------------- | ------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------ |
| Lazy     | Data is fetched with the first request that needs it | Fast application start and no work for data that is never requested | First request can be slow and depends on the external APIs                                       |
| Eager    | All data is fetched once when the backend starts     | Requests are fast and independent of the external APIs afterwards   | Slow start and the application has to cope with partially loaded data if a source is unavailable |

Because the cache sits behind `IMetricProvider`, switching between the two approaches only affects the data layer and potentially the startup code, but not the service or HTTP layer. The cache lives only in RAM and is empty after a restart. Persisting it across restarts could be a possible extension for later development phases.

### 6.5 Interaction

The sequence below shows the lazy approach. With the eager approach, the fetch- and store-steps run at startup, meaning the alternative branch is never taking during request.

```mermaid
sequenceDiagram
    actor U as User

    participant FE as Frontend

    box HTTP layer
        participant API as Routes
    end

    box Service layer
        participant F as CityExplorerFacade
        participant CS as CatalogueService
        participant S as ScoringService
    end

    box Data layer
        participant P as MetricProvider
        participant C as MetricCache
        participant A as Source adapters
    end

    participant X as External APIs

    U->>FE: set priorities
    FE->>API: GET /api/scores
    API->>F: initialize score computation<br/> with given priorities
    F->>CS: get cities and metric definitions
    CS-->>F: cities and metrics
    F->>P: get observations
    P->>C: lookup
        alt not in cache
        P->>A: fetch missing observations
        A->>X: HTTPS requests per source
        X-->>A: raw responses
        A-->>P: observations
        P->>C: store
    end
    P-->>F: observations
    F->>S: get scores for with given observations metrics and priorities
    S-->>F: category and overall scores per city
    F-->>API: result
    API-->>FE: JSON
    FE-->>U: ranking, map and charts
```

### 6.6 Resillience to errors

As already mentioned in the third section, missing data must not break the results. This does not only apply to single metrics, but also to sources in general. If fetching from a source fails, e.g. due to network errors or malformed responses, this must be handled gracefully. Missing values need to be excluded from scoring and marked in the UI. The exact way errors are communicated, both between the external APIs and the backend and between the backend and the frontend, will be defined during the implementation.

## 7. Team and division of labour

| Member            | Completed contributions                                                                                                                                                                                                                                                                                                                          | Future contributions                                                                                                                                                                                            |
| ----------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Daniel Albu       | <ul><li>Topic discussion participation</li><li>API research</li><li>Extensive backend design collaboration</li><li>Backend structure planning</li><li>Meeting notes and data organisation</li><li>Contribution to prototype submission</li></ul>                                                                                                 | <ul><li> Contributing to data storage structure implementation</li><li>Contributing to services calculations and ingestion implementation </li><li>Contributing to unit testing and integration testing </li></ul>                                                                                                                                                                                     |
| Jan Felix Fuchs   | <ul><li>Topic discussion participation</li><li>Repository setup and first frontend implementation</li><li>Suggestions for UI improvements</li><li>Backend design collaboration</li><li>Significant documentation and diagrams for prototype submission</li><li>Backend structure planning</li><li>Contribution to prototype submission</li></ul> | <ul><li>Implementation of adapaters</li><li>Implementation of city catalogue</li><li>Future React implementations, as addition to Jingjing future contributions</li></ul>                                       |
| Jingjing Yang     | <ul><li>Topic discussion participation</li><li>Prototype design in Figma</li><li>Continued React frontend implementation</li><li>Common discussion on backend structure</li><li>Contribution to prototype submission</li></ul>                                                                                                                   | <ul><li>Future React implementations, e.g. comparison page, sorting order</li><li>Implementation of API contracts between frontend and backend</li><li>HTTP layer implementation</li><li>Unit testing</li></ul> |
| Miquel Agudo Juan | <ul><li>Topic discussion participation</li><li>Contribution to prototype design in Figma</li><li>API research</li><li>API testing</li><li>Research on process-blocking behaviour and potential problems</li><li>Common discussion on backend structure</li><li>Contribution to prototype submission</li></ul>                                    | <ul><li>Participating in the implementation of the API source adapters</li><li>Support in the data storage structure implementation</li><li>Participating in the backend testing and validation of data fetching functions</li><li>Support in data normalization logic for scoring calculations</li></ul>                                                                                                                                                                                     |

Documentation, code review and testing are shared. Responsibilities may change during the project but will be documented.

**[TBD: remove once future contributions are set]**

> Potential future tasks
>  Member: Jingjing Yang
> - Prototyping for comparison page
> - More React implementations, e.g.
>   - fixing existing errors
>   - adding details to existing components
>   - creating comparison page
>   - implementation of API contracts towards backend
> - Backend implementations
>   - implementation of HTTP layer
>   - implementation of adapaters
>   - implementation of data storage and organisation
>   - writing unit tests
>   - creating catalogue for cities
>   - planning and implementing scoring calculation

## 8. Use of AI tools

| Area                 | Tool             | How it was used                                                                             | Member            |
| -------------------- | ---------------- | ------------------------------------------------------------------------------------------- | ----------------- |
| Frontend development | ChatGPT 6 (Web)  | Assisted with React implementation                                                          | Jingjing Yang     |
| Backend development  | ChatGPT 6 (Web)  | Learning more about interface design                                                        | Daniel Albu       |
| Backend development  | ChatGPT 6 (Web)  | Design pattern usage and implementation guidance                                            | Daniel Albu       |
| Backend development  | Gemini (Web)     | API testing                                                                                 | Miquel Agudo Juan |
| Backend development  | Gemini (Web)     | Learning about C++ libraries                                                                | Miquel Agudo Juan |
| Idea brainstorming   | Claude (Desktop) | Evaluated initial topic ideas for feasibility and project requirements after own assessment | Jan Felix Fuchs   |
| Document creation    | Claude (Desktop) | Language refinement on submission document                                                  | Jan Felix Fuchs   |
