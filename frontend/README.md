# European City Explorer — Frontend

> Note: Detailed explanations to the backend can be found in the corresponding README file inside the backend directory. An overview on the project can be found from the README file inside the root of this repository.
>
> - [README.md for the backend](/backend/README.md)
> - [README.md for the project overview](../README.md)

## Overview

The frontend provides an interactive interface for exploring, comparing, and ranking European capitals based on user preferences.

The frontend retrieves city information and scores from the backend API.

## Technologies

- **React 19:** Frontend UI framework.
- **Vite 8:** Development server and build tool.
- **Mantine UI 9:** UI components and styling.
- **React Router 8:** Page navigation.
- **React Simple Maps 5:** Interactive map visualization.
- **Mantine Charts / Recharts:** Charts for preferences and city scores.
- **Phosphor Icons:** Application icons.
- **flag-icons:** SVG country flags for consistent display across platforms.
- **i18n-iso-countries:** Country code conversion for flag display.

## Project Structure

```
src/
├── api/               # Backend API requests
├── assets/            # Geographic data
├── components/
│   ├── common/        # Shared components, including loading and country flags
│   ├── guide/         # How to Use guide
│   ├── layout/        # Layout and navigation
│   ├── map/           # Map and markers
│   └── preferences/   # Sliders and pie chart
├── config/            # Category metadata, routes, and score/rank colors
├── context/           # Shared city data, API loading, and preference state
├── pages/             # Explore, ranking, comparison, and guide pages
├── main.jsx           # Application entry point
├── main.css           # Global styles
└── theme.js           # Mantine theme configuration
```

## Features

- **Explore Map:** Interactive city map with zoom controls, rank-based marker colors, country flags, and hover tooltips showing city rankings and category scores.
- **City Preferences:** Adjustable category weights (1–5).
- **Preference Distribution:** Pie chart showing the selected weights.
- **City Rankings:** Rank cities by overall weighted score or individual categories, with ascending and descending sorting.
- **City Comparison:** Compare two or three selected cities and their category scores side by side.
- **How to Use:** Guide explaining the application's features and interactions.
- **Loading State:** Delayed loading display with elapsed time, automatic API retries, and a Try Again option if loading takes too long.

## Development

### Run Locally

Requirements: Node.js and npm. The backend should be running at `http://localhost:8080` to provide city data and scores.

From the project root, run:

```bash
cd frontend
npm install
npm run dev
```

Alternatively you can run the following command from the project root, which uses a custom npm script

```bash
npm run frontend
```

Both ways enable hot-reloading for a faster application of changes during development. You can then open `http://localhost:5173` in your browser (or the URL printed by Vite).

During local development, Vite proxies `/api` requests to `http://localhost:8080`, so the frontend can use relative API paths.

If the backend is not ready, the frontend automatically retries API requests and displays a loading state when necessary. If the retry limit is reached, users can click **Try Again** to restart the requests.

## Data Retrieval Issues

The frontend displays technical failures returned by `/api/scores`:

- `NOT_FOUND`: Handled by the backend scoring logic; not shown as a technical warning.
- `TIMEOUT`, `HTTP_ERROR`, `PARSE_ERROR`: Displayed as data retrieval issues.

Technical failures are shown in the **Sidebar** (global summary) and **City HoverCards** (city-specific details).

### Mock Testing

Since technical failures rarely occur with the current data sources, mock failures are available for frontend testing in `src/mocks/mockFailures.js`.

Enable mock mode in `.env.local`:

```env
VITE_MOCK_FAILURES=true
```

Then restart the frontend:

```bash
npm run dev
```

Mock mode replaces backend failures with sample `TIMEOUT`, `HTTP_ERROR`, and `PARSE_ERROR` records while keeping real city scores.

To use real backend failures again, set `VITE_MOCK_FAILURES=false` and restart the frontend.

Mock mode only works in development and tests the frontend display, not the backend adapters.
