# European City Explorer (team four) – Prototype Submission and Initial Design

> Items marked **[TBD]** are still open or must be filled in before submission.

## 1. Overview and use case

**European City Explorer** helps users find out which European capital fits their personal preferences. The user sets a priority (1–5) for each predefined category (e.g. housing or labour market). The application then shows, for a predefined list of European capitals (~20 cities), a score from 1 to 100 per category and an overall score describing how well the city matches the user's priorities. At the first stage, the result can be viewed by interacting with a map of Europe. Later, both a ranking view as well as a comparison view using charts will be added.

## 2. Prototype

We have created both, a Figma prototype and a first React implementation following this prototype. The backend is not implemented yet, which is why the React prototype currently works with local, static data and computes scores as simple averages.

Note that there are some smaller differences between the prototype and the first React implementation. For example, the prototype uses priorities from zero to four, but the React implementation uses values from one to five. Additionally, the implementation uses slider components for the priority input while the prototype does not.

## 3. Data sources and data handling

### 3.1 Candidate sources

| Source                   | Category                              | Example metrics                                             | Level                     | Notes                                                                                                 |
| ------------------------ | ------------------------------------- | ----------------------------------------------------------- | ------------------------- | ----------------------------------------------------------------------------------------------------- |
| Eurostat City Statistics | Housing, labour market and population | Monthly rent, unemployment rate and population density      | City                      | Needs Eurostat city codes; Coverage and latest year differ by city and indicator                      |
| Open-Meteo               | Climate and air quality               | Daily mean temperature, precipitation and sunshine duration | City (coordinate based)   | Needs city coordinates; Archive covers full years                                                     |
| OpenStreetMap / Overpass | Infrastructure and amenities          | Hospitals, parks and transit stops per km²                  | City (bounding box based) | Longer waiting times, requires caching                                                                |
| World Bank               | Macroeconomics                        | GDP per capita and life expectancy                          | Country                   | Provided date is country-wide                                                                         |
| OpenAlex                 | Education and science                 | Number of universities per city                             | City                      | Response includes non-academic institutions, must be filtering                                        |
| Nominatim                | Supporting (geocoding)                | Coordinates and bounding box                                | City                      | Strict usage policy identifying user; Only used once to build the city registry, not per user request |

### 3.2 City identification across APIs

When fetching date from these different APIs it needs to be considered that each API identifies a city differently (e.g. Eurostat city code, coordinates, or city name). The backend therefore holds a city registry, a static configuration file maintained by the group including the required information for each API, e.g.

- internal city id, name and country iso code
- Eurostat city code
- coordinates and bounding box (obtained once via Nominatim, then stored)

On a component level, each source adapter then translates the registry entries into what the corresponding API needs. A new city is added by adding a registry entry.

### 3.3 Reference year policy

When using the APIs it needs to be considered that not all sources necessarily provide data for the same years. Mixing years within one metric might distort comparisons, which is why the following approach will be suggested:

- Time-series sources (e.g. Open-Meteo) use a fixed reference period for all cities (e.g. the last complete calendar year), so all cities are directly comparable.
- Statistical sources (e.g. Eurostat and World Bank) use a most recent year for which a sufficient share of the citites has a value (e.g. with a threshold of 75%). Cities with only older values may be included up to a maximum age (e.g. five years) and flagged. Otherwise, the value is treated as missing. **[TBD: how is this done on a code level?]**
- Snapshot sources (e.g. Overpass) are based on the retrieval time and therefore should be labelled with this time.

With each metric, the reference year should be returned by the API to the frontend to show it in the UI. This approach forms a compromise between ensuring comparability and coverage.

### 3.4 Missing data

Missing metric values need to be excluded from the calculations. A category without any value needs to shown correspondingly and excluded from the overall score. In these cases the user needs to be informed via the UI. **[TBD: can this be avoided by only choosing available cities in the first place? This logic should still be available then]**

## 4. Scoring

The prototype currently uses a plain average calculation for the scoring calculation. This is not method is not final. In theory, a variety of statistical methods could be applied, but since this is not to be considered the core of the project, simpler methods should be sufficient. One approach would be...

1. Normalise each metric across the city `x = (value - min) / (max - min)` (inverted if lower values are better, e.g. with unemployment). Then scale the result to a value between 1 and 100 `(1 + 99 * x)`.
2. Calculate a category score using the average of the normalized metrics of that category.
3. Calculate the overall score using the weighted average of the category score, including the user's priorities (1 to 5) as weights.

## 5. Technologies

| Area                 | Technologies                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                |
| -------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Frontend             | <ul><li>React 19<li>Vite (build tool)</li><li>React Router (routing)</li><li>[Mantine](https://www.npmjs.com/package/@mantine/core) (pre-build components)</li><li>[Recharts](https://www.npmjs.com/package/@mantine/charts) (charts; used through Mantine)</li><li>[react-simple-maps](https://www.npmjs.com/package/react-simple-maps) (map component)</li><li>[Phosphor Icons](https://www.npmjs.com/package/@phosphor-icons/react) (icons)</li><li>ESLint (static code analysis)</li><li>Prettier (code formatting)</li><li>Node.js (runtime)</li></ul> |
| Backend              | <ul><li>C++17</li><li>CMake (build tool)</li><li>[cpp-httplib](https://github.com/yhirose/cpp-httplib) (HTTP library)</li><li>[Catch2](https://github.com/catchorg/Catch2?utm_source=chatgpt.com&tab=BSL-1.0-1-ov-file) (unit testing)</li><li>[nlohmann/json](https://github.com/nlohmann/json) (JSON parsing)</li><li>(data processing) **[TBD: add technology]**</li></ul>                                                                                                                                                                               |
| Design / prototyping | Figma                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       |

Note: the application runs only locally. The backend is built using CMake and the frontend is started using the Vite dev server. Instructions on how to run the application can be found in the [README.md](../../README.md).

## TODO 6. Architecture

### 6.1 Overall structure

The application consists of a **thin React frontend** and a **C++ backend**:

- The frontend only handles input, presentation and visualisation.
- The backend owns all data access, aggregation and scoring. It calls the external APIs, normalises the data and computes the scores.
- The frontend talks only to the backend REST API (few endpoints, JSON).

Reasons: the assignment places the core functionality in C++/Java and does not allow a full web application; keeping the logic in one backend makes it unit-testable without a UI; the frontend is independent of the number and format of the external APIs; and adding sources only affects the backend [QUESTIONABLE].

```mermaid
flowchart LR
    User((User)) --> UI

    subgraph FE["Frontend (React + Vite)"]
        UI["UI components<br/>priorities, ranking, map, charts"]
        APIC["Backend API client"]
        UI --> APIC
    end

    APIC -- "REST / JSON" --> HTTP

    subgraph BE["Backend (C++17)"]
        HTTP["HTTP layer<br/>routes, validation, JSON mapping"]
        FAC["CityExplorerService<br/>(Facade)"]
        SCORE["Scoring engine<br/>normalisation + aggregation"]
        REG["Registry<br/>cities + metric definitions"]
        PROV["Metric provider layer<br/>cache + source adapters"]
        HTTP --> FAC
        FAC --> SCORE
        FAC --> REG
        FAC --> PROV
    end

    PROV -- "HTTPS" --> EXT["External APIs<br/>Eurostat, Open-Meteo, Overpass,<br/>World Bank, OpenAlex"]

```

### 6.2 Components and responsibilities

| Component                     | Responsibility                                                                                                                          |
| ----------------------------- | --------------------------------------------------------------------------------------------------------------------------------------- |
| UI components                 | Priority input, ranking, map and charts, city detail view, display of reference years and data limitations                              |
| Backend API client (frontend) | Only place in the frontend that calls the backend; maps responses to UI models                                                          |
| HTTP layer                    | Defines routes, validates requests, converts between JSON and internal types; contains no business logic                                |
| CityExplorerService           | Single entry point to the backend logic; coordinates registry, providers and scoring                                                    |
| Registry                      | Loads city list and metric definitions (category, source, unit, "higher is better" flag, level, reference-year rule) from configuration |
| Metric provider layer         | Delivers raw metric values per city and metric in one common format; hides caching and the individual APIs                              |
| Source adapters               | One per external API; build requests, parse responses, map city identifiers, report errors/missing values                               |
| Scoring engine                | Normalises values and computes category and overall scores according to the chosen strategies                                           |

### 6.3 Backend REST API (first draft, about five endpoints)

| Endpoint               | Purpose                                                                                                                          |
| ---------------------- | -------------------------------------------------------------------------------------------------------------------------------- |
| `GET /api/cities`      | List of cities (id, name, country, coordinates)                                                                                  |
| `GET /api/categories`  | Categories and their metrics (labels, units, level)                                                                              |
| `POST /api/scores`     | Input: priority per category (and optionally a city subset). Output: category scores and overall score (1–100) per city, ranking |
| `GET /api/cities/{id}` | Details of one city: all metrics with raw value, normalised value, reference year, source                                        |
| `GET /api/sources`     | Data provenance: sources, reference years, retrieval times, data level                                                           |

### 6.4 Interaction

```mermaid
sequenceDiagram
    actor U as User
    participant FE as Frontend
    participant API as HTTP layer
    participant F as CityExplorerService
    participant P as Metric providers (cache + adapters)
    participant S as Scoring engine
    participant X as External APIs

    U->>FE: set priorities (1-5 per category)
    FE->>API: POST /api/scores
    API->>F: computeScores(priorities)
    F->>P: getMetricValues(all cities, all metrics)
    alt not in cache
        P->>X: HTTPS requests per source
        X-->>P: raw responses
        P->>P: parse to common format, store in cache
    end
    P-->>F: metric values (value, reference year, level)
    F->>S: normalise and aggregate(values, priorities)
    S-->>F: category and overall scores per city
    F-->>API: result
    API-->>FE: JSON
    FE-->>U: ranking, map, charts

```

### 6.5 Caching and resilience

The raw metric values do not depend on the user's priorities and change rarely (yearly statistics). Fetching data and computing scores are therefore separated: data is fetched once, cached (in memory and optionally as a file on disk), and the cheap scoring step runs on every request. Benefits are fast responses, fewer calls to rate-limited APIs, and the application stays usable when an API such as Overpass is temporarily unavailable.

## 8. Team and division of labour

**[TBD: fill in names and actual contributions]**
| Member | Completed contributions | Future contributions |
|---|---|---|
| [Member 1] | <ul><li>Topic suggestions and agreement</li><li>Prototype design in Figma</ul> | <ul></ul> |
| [Member 2] | <ul><li>Topic suggestions and agreement</li><li>Repository setup</li><li>First React implementation</li></ul> | |
| [Member 3] | <ul><li>Topic suggestions and agreement</li><li>Extensive API research and testing</li></ul> | |
| [Member 4] | <ul><li>Topic suggestions and agreement</li><li>Extensive API research and testing</li><li>Protocoling meetings</li></ul> | |

Documentation, code review and testing are shared. Responsibilities may change throughout the project but will be document.

> Potential future tasks
>
> - More React implementations
> - Prototype Design for ranking and comparison
> - Backend implementations: HTTP layer, API contracts, Adapaters, city registry, scoring calulcation, caching, unit testing

## 9. TODO Use of AI tools

| Area      | Tool      | How it was used | Member    |
| --------- | --------- | --------------- | --------- |
| **[TBD]** | **[TBD]** | **[TBD]**       | **[TBD]** |
