# KerNex
### A C++17 Operating System Simulator

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-blue?style=for-the-badge&logo=cplusplus&logoColor=white" />
  <img src="https://img.shields.io/badge/Backend-C%2B%2B-orange?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Frontend-HTML%20%7C%20CSS%20%7C%20JS-yellow?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Architecture-Modular-success?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Standard-C%2B%2B17-blueviolet?style=for-the-badge" />
</p>

<p align="center">
  <b>Understand how an operating system manages processes, schedules CPU time, and allocates memory — through an interactive simulation.</b>
</p>

---

## Overview

**KerNex** is a C++17-based operating system simulator that demonstrates fundamental operating system concepts through a web-based dashboard.

It brings together process management, CPU scheduling, memory allocation, and page replacement algorithms in one interactive environment.

Instead of treating operating system concepts as isolated theoretical algorithms, KerNex provides a unified simulation where users can create and manage processes, experiment with different scheduling strategies, and observe how resource-management decisions affect execution.

The project combines object-oriented programming, algorithm design, concurrency control, REST-based communication, and frontend development.

## Dashboard

<p align="center">
  <img src="docs/images/dashboard.png" alt="KerNex Dashboard" width="100%" />
</p>

<p align="center">
  <i>KerNex interactive dashboard — replace this placeholder with an actual application screenshot.</i>
</p>

## Core Features

| Module | Capabilities |
|---|---|
| Process Management | Create, manage and terminate processes |
| CPU Scheduling | FCFS, SJF, SRTF, Priority, Round Robin |
| Memory Allocation | First Fit, Best Fit, Worst Fit |
| Page Replacement | FIFO and LRU |
| Persistence | Process information stored in a local file |
| Web Dashboard | Browser-based interface |
| REST API | Communication between frontend and C++ backend |
| Synchronization | Mutex-based process management |

## System Architecture

KerNex follows a modular architecture that separates the presentation layer, HTTP communication, process management, and operating-system simulation logic.

```mermaid
flowchart TD
    A["Web Dashboard"] -->|"HTTP / REST"| B["C++ HTTP Server"]
    B --> C["API Layer"]
    C --> D["Process Manager"]
    D --> E["CPU Scheduler"]
    D --> F["Memory Manager"]
    E --> G["Scheduling Algorithms"]
    F --> H["Allocation Strategies"]
    F --> I["Page Replacement"]
    D <--> J[("processes.txt")]
```

### Execution Flow

```mermaid
sequenceDiagram
    participant U as User
    participant UI as Dashboard
    participant API as C++ Server
    participant PM as Process Manager
    participant OS as OS Modules
    participant DB as Local Storage

    U->>UI: Create or manage process
    UI->>API: HTTP Request
    API->>PM: Process operation
    PM->>OS: Execute simulation
    OS-->>PM: Return result
    PM->>DB: Persist process state
    PM-->>API: Updated process data
    API-->>UI: JSON Response
    UI-->>U: Update dashboard
```

## Operating System Concepts

### 1. CPU Scheduling

KerNex implements five CPU scheduling algorithms:

| Algorithm | Scheduling Type | Description |
|---|---|---|
| FCFS | Non-preemptive | Executes processes in arrival order |
| SJF | Non-preemptive | Selects the process with the shortest burst time |
| SRTF | Preemptive | Selects the process with the shortest remaining time |
| Priority | Priority-based | Selects processes according to priority |
| Round Robin | Preemptive | Allocates CPU time using a time quantum |

The scheduling module allows different strategies to be explored within the same simulation environment.

### 2. Memory Allocation

Three contiguous memory allocation strategies are implemented:

- **First Fit:** Allocates the first sufficiently large available block.
- **Best Fit:** Allocates the smallest block that can accommodate the request.
- **Worst Fit:** Allocates the largest available block.

### 3. Page Replacement

KerNex includes two classic page replacement algorithms:

- **FIFO (First In, First Out):** Replaces the page that entered memory earliest.
- **LRU (Least Recently Used):** Replaces the page that has remained unused for the longest time.

These algorithms demonstrate how memory-management policies influence page replacement decisions.

## Object-Oriented Design

The backend uses object-oriented programming principles to keep the simulation modular and maintainable.

| Principle / Pattern | Application |
|---|---|
| Encapsulation | Keeps process and manager state controlled |
| Inheritance | Supports shared behavior across related classes |
| Polymorphism | Allows interchangeable algorithm implementations |
| Strategy Pattern | Supports alternative scheduling and allocation strategies |
| Factory Pattern | Organizes object creation |
| Template Method | Structures common algorithm execution workflows |

## Technology Stack

| Layer | Technology |
|---|---|
| Core Language | C++17 |
| Backend | C++ HTTP server |
| HTTP Library | cpp-httplib |
| Frontend | HTML, CSS, JavaScript |
| Communication | REST API |
| Synchronization | C++ Mutex |
| Persistence | File-based storage |
| Build | g++ |

## Project Structure

```text
KerNex/
│
├── backend/
│   ├── main.cpp
│   └── httplib.h
│
├── frontend/
│   ├── index.html
│   ├── app.html
│   ├── style.css
│   └── app.js
│
├── tests/
│   └── test.cpp
│
├── .gitignore
└── README.md
```

*The tree above describes the main project organization; adjust individual filenames if your local version differs.*

## Getting Started

### Prerequisites

- C++17-compatible compiler
- g++ (MinGW or MSYS2 on Windows)
- Git
- Modern web browser

### 1. Clone the Repository

```bash
git clone https://github.com/snape0931/KerNex.git
cd KerNex
```

### 2. Download the HTTP Header

```bash
curl -L -o backend/httplib.h https://raw.githubusercontent.com/yhirose/cpp-httplib/v0.18.3/httplib.h
```

### 3. Compile the Backend

**Linux:**

```bash
g++ -std=c++17 -pthread backend/main.cpp -o kernex
```

**Windows (MinGW):**

```bash
g++ -std=c++17 -pthread backend/main.cpp -o kernex.exe -lws2_32
```

### 4. Run KerNex

```bash
./kernex
```

On Windows:

```bash
.\kernex.exe
```

### 5. Open the Dashboard

Navigate to:

```text
http://localhost:8080
```

## Testing

KerNex includes a test program for validating core simulation functionality.

Compile the tests:

```bash
g++ -std=c++17 tests/test.cpp -o test.exe -static
```

Run:

```bash
./test.exe
```

## Design Considerations

- **Modularity:** Separate responsibilities across process management and simulation modules.
- **Synchronization:** Mutex-based protection for shared process state.
- **Persistence:** Process information is maintained using local file storage.
- **Extensibility:** The architecture supports adding new scheduling and memory-management strategies.

## Current Limitations

- CPU and memory utilization percentages are simulated rather than measured from the host operating system.
- Dashboard charts represent simulation data, not actual hardware performance.
- The application is an educational simulator, not a production operating system or kernel.

## Roadmap

- [ ] Add Gantt chart visualization for CPU scheduling.
- [ ] Add scheduling performance comparisons.
- [ ] Introduce additional memory-management algorithms.
- [ ] Add process execution history.
- [ ] Improve automated test coverage.
- [ ] Add more detailed memory visualization.
- [ ] Improve API error handling and validation.

## Learning Outcomes

Building KerNex involves practical application of:

- Operating System fundamentals
- CPU scheduling and memory management
- Object-Oriented Programming in C++
- Design patterns and modular architecture
- Multithreading and synchronization
- REST API development
- Frontend-backend integration
- Algorithm implementation and testing

## Author

**Saumya Srivastava**

BITS Pilani, K. K. Birla Goa Campus

[GitHub](https://github.com/snape0931)

---

<p align="center">
  <b>KerNex — Exploring the mechanics behind an operating system.</b>
</p>
