# European City Explorer — Frontend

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

## Project Structure

```
src/
├── api/               # Backend API requests
├── assets/            # Geographic data
├── components/
│   ├── layout/        # Layout and navigation
│   ├── map/           # Map and markers
│   └── preferences/   # Sliders and pie chart
├── config/            # Category metadata, routes, and score colors
├── context/           # Shared city data and preference state
├── pages/             # Explore, ranking, and comparison pages
├── main.jsx           # Application entry point
├── main.css           # Global styles
└── theme.js           # Mantine theme configuration
```

## Features

- **Explore Map:** Interactive city map with zoom controls and score-based markers.
- **City Preferences:** Adjustable category weights (1–5).
- **Preference Distribution:** Pie chart showing the selected weights.
- **City Rankings:** Sort cities by overall weighted score or individual categories.
- **City Comparison:** Compare selected cities and their category scores side by side.

## Development

### Run Locally

Requirements: Node.js and npm. The backend should be running at `http://localhost:8080` to provide city data and scores.

From the project root, run:

```bash
cd frontend
npm install
npm run dev
```

Open `http://localhost:5173` in your browser (or the URL printed by Vite).

During local development, Vite proxies `/api` requests to `http://localhost:8080`, so the frontend can use relative API paths.

For backend setup and additional project instructions, see the [root README](../README.md).
