# European City Explorer (team four) – Instructions and Overview

> Note: Course-related submissions can either be found from the documentation directory or from the list below
>
> - [First submission (Prototype submission)](/docs/submissions/Prototype_Submission.md)
> - [Second submission (Midterm submission)](/docs/submissions/Midterm_Submission.md)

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

### Prerequisites

The following tools and their given versions must be installed before setting up the project:
| Tool | Version | Purpose |
|---|---|---|
| Node.js and npm | v22.12+ | Setting up frontend environment and managing dependencies |
| C++ compiler | Supporting C++17 | Compiling C++ code |
| CMake | 3.20+ | Configuring and building C++ code |
| Git | | Downloading backend dependencies|
| Internet connection | | Calling external APIs and downloading dependencies during initial setup |

### Setup and running

The application needs two terminals, one for the backend and one for the frontend. The backend should be started first. All following commands are run from the repository root.

#### 1. Start the backend

In a first terminal execute the following command depending on the operating system:

```bash
npm run backend:windows
```

or

```bash
npm run backend:unix
```

This command configures and builds the backend with CMake and then starts the server on `http://localhost:8080`. Notice that all backend dependencies are downloaded automatically by CMake, so no manual installation of C++ libraries is needed. Therefore, the first run might take a little longer.

#### 2. Start the frontend

In a second terminal execute the following command:

```bash
npm run frontend
```

This command installs the frontend dependencies and starts the Vite development server. Notice that all frontend dependencies are downloaded automatically as the script behind the command runs `npm install`. Therefore, the first run might take a little longer. Open `http://localhost:5173` inside a browser to use the application.

#### 3. Stopping the application

In order to stop the application close both terminals or press `Ctrl+C` in each terminal.

### Development notes

As the frontend is run using the Vite development server, changes are applied immediately in the browser (hot reload). Backend changes on the other hand require a stop and rebuild of the server. This can simply be done be closing the backend terminal (or pressing `Ctrl+C` inside the terminal) and rerunning the starting command.
