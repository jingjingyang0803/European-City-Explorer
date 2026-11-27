# European City Explorer (team four) – Instructions and Overview

> Note: Course-related submissions can either be found from the documentation directory or from the list below
>
> - [First submission (Prototype submission)](/docs/submissions/Prototype_Submission.md)
> - [Second submission (Midterm submission)](/docs/submissions/Midterm_Submission.md)
> - [Third submission (Final submission)](/docs/submissions/Final_Submission.pdf)

> Note: Detailed explanations to the front- and backend can be found in the corresponding README files inside the directories. This file focuses on a brief overview of the repository as well as the instructions on how to set everything up.
>
> - [README.md for the frontend](/frontend/README.md)
> - [README.md for the backend](/backend/README.md)

## Project

This repository was created as part of the course COMP.SE.110 Software Design at Tampere University. More precisely, it contains the group work of the following four members, forming the group "team-four":

- Daniel Albu
- Jan Felix Fuchs
- Jingjing Yang
- Miquel Agudo Juan

The repository holds an application, called the European City Explorer, which helps users to find out which European capital fits their personal preferences the most regarding a list of predefined categories. To achieve this, the application internally retrieves data about the cities from multiple independent third-party APIs, combines it and visualizes it using a map and charts.

## Overview repository structure

The repository is divided into three main parts:

- The [frontend directory](./frontend) contains the code and files, which are part of the application's frontend.
- The [backend directory](./backend) contains the code and files, which are part of the application's backend.
- The [documentation directory](./docs) contains all files which are related to the documentation of the project, including files for the submissions.

More details, especially on the front- and backend, can be found from the individual README files:

- [README.md for the frontend](/frontend/README.md)
- [README.md for the backend](/backend/README.md)

License related matters can be found from the [LICENSE.md](./LICENSE.md) file inside the root directory.

## Setup instructions

> Note: The application can only be run locally. No hosting is involved and no credentials need to be provided.

### Tested environment

Running the application was verified on the following setup. Using the same (or newer) versions is recommended.

| Component        | Version                                                                  |
| ---------------- | ------------------------------------------------------------------------ |
| Operating system | macOS 26.5.2 (Apple Silicon, arm64)                                      |
| Node.js / npm    | v24.8.0 / 11.6.0                                                         |
| CMake            | 4.4.4                                                                    |
| C++ compiler     | Apple Clang 21.0.0                                                       |
| Git              | 2.49.0                                                                   |
| Terminal         | VS Code integrated terminal or macOS Terminal (both verified)            |
| Browsers         | Chrome 158.0.8127.38 (arm64), Firefox 152.0.6 (64-bit)                   |
| Network          | Regular internet connection, no VPN (verified at home and using eduroam) |

### Prerequisites

The following tools and their given (minimum) versions must be installed before running the application:

| Tool                | Version          | Purpose                                                                 |
| ------------------- | ---------------- | ----------------------------------------------------------------------- |
| Node.js and npm     | v22.12+          | Setting up frontend environment and managing dependencies               |
| C++ compiler        | Supporting C++17 | Compiling C++ code                                                      |
| CMake               | 3.20+            | Configuring and building C++ code                                       |
| Git                 | any recent       | Downloading backend dependencies                                        |
| Internet connection | –                | Calling external APIs and downloading dependencies during initial setup |

C++ libraries (cpp-httplib, nlohmann/json and Catch2) are downloaded automatically by CMake. libcurl is taken from the system if available, which is the case on macOS, so no manual installation is needed there. On Windows, CMake downloads and builds libcurl automatically if it is not found on the system.

### Setup and running

The application needs two terminals, one for the backend and one for the frontend. The backend should be started first. All following commands are run from the repository root.

#### 0. Clone the repository

```bash
git clone https://course-gitlab.tuni.fi/compse110-fall2026/team-four.git
cd team-four
```

#### 1. Start the backend

Terminal 1:

```bash
npm run backend:unix        # macOS / Linux
npm run backend:windows     # Windows
```

This builds the backend with CMake. The first run downloads the dependencies and may take a few minutes. Afterwards the backend server is started.

At startup the backend loads data from external sources (eager fetching). While the console shows `Loading external sources please wait..` with a spinner, the server is not yet ready. The backend is ready when the console shows:

```text
Ingestion complete!
Starting Server..
Listening on http://localhost:8080
```

#### 2. Start the frontend

Terminal 2:

```bash
npm run frontend
```

This installs the frontend dependencies via `npm install` (first run only) and starts the Vite development server. It is ready when the console shows `Local: http://localhost:5173/`. Open that URL in a browser.

If the backend is still loading, the frontend shows a loading bar and retries automatically. If no connection could be established within about a minute, click _Try Again_.

#### 3. Stopping the application

Press `Ctrl+C` in each terminal.

### Overview of commands

| Command                                               | Purpose                                                               |
| ----------------------------------------------------- | --------------------------------------------------------------------- |
| `npm run backend:build`                               | Configures and builds the backend without starting it                 |
| `npm run backend:unix` <br> `npm run backend:windows` | Builds the backend and starts the server on port 8080                 |
| `npm run frontend`                                    | Installs frontend dependencies and starts the dev server on port 5173 |

Commands related to the backend tests can be found in [backend/tests/README.md](/backend/tests/README.md).

### Troubleshooting

| Problem                                                            | Solution                                                                                                 |
| ------------------------------------------------------------------ | -------------------------------------------------------------------------------------------------------- |
| Frontend stays on the loading screen                               | The backend is probably still loading data. Wait until the backend is running and then click _Try Again_ |
| Port 8080 or 5173 already in use                                   | Stop the process using the port and restart                                                              |
| `npm run` is blocked on Windows PowerShell due to execution policy | Use `npm.cmd run backend:windows` and `npm.cmd run frontend`                                             |
| CMake or Node.js version too old                                   | Update to the minimum versions listed above.                                                             |
| `npm audit` reports vulnerabilities after `npm install`            | These come from development dependencies and do not affect running the application locally.              |

### Development notes

The frontend runs on the Vite development server, so changes are applied immediately (hot reload). Backend changes require stopping the server (`Ctrl+C`) and rerunning the start command.
