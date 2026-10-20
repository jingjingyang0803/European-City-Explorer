# European City Explorer — Frontend

## Overview

The frontend provides an interactive interface for exploring and ranking European capitals based on user preferences.

The current prototype uses dummy data.

## Tech Stack

- React + Vite
- Mantine UI
- React Router
- React Simple Maps
- Phosphor Icons

## Project Structure

```
src/
├── assets/            # Geographic data
├── components/
│   ├── layout/        # Layout and navigation
│   ├── map/           # Map and markers
│   ├── preferences/   # Sliders and pie chart
│   └── ranking/       # Ranking chart
├── data/              # Dummy data
├── pages/             # Application pages
├── routes/            # Routing
└── utils/             # Scoring and ranking logic
```

## Features

- **Explore Map:** Interactive city map with zoom controls and score-based markers.
- **City Preferences:** Adjustable category weights (1–5).
- **Preference Distribution:** Pie chart showing the selected weights.
- **City Rankings:** Sort cities by overall weighted score or individual categories.
- **City Comparison:** Planned for future development.

## Development

For setup and running instructions, see the [root README](../README.md).

The current frontend uses local dummy data. Backend integration is planned for later development.
