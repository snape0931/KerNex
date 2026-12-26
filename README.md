# KerNex

**A C++17 Operating System Simulator with an Interactive Web Dashboard**

KerNex is a lightweight operating system simulator built using C++17. It demonstrates fundamental operating system concepts through process management, CPU scheduling, memory allocation, and page replacement algorithms.

The project combines a C++ backend with a browser-based dashboard, allowing users to interact with simulated OS operations through a REST API.

## Features

- **Process Management:** Create, manage, and terminate processes.
- **CPU Scheduling:** Simulate FCFS, Shortest Job First (SJF), Priority Scheduling, and Round Robin.
- **Memory Management:** Explore First Fit, Best Fit, and Worst Fit memory allocation strategies.
- **Page Replacement:** Implement FIFO and Least Recently Used (LRU) algorithms.
- **Web Dashboard:** Interact with the simulator through a browser-based interface.
- **REST API:** Connect the frontend to the C++ backend.
- **Thread Safety:** Protect shared process-management state using mutexes.

## Architecture

The project follows a layered architecture:

```text
          Browser Dashboard
                  |
                  v
              REST API
                  |
                  v
        ProcessManager (Mutex)
                  |
          -----------------
          |               |
          v               v
       Scheduler        Memory
```

The browser communicates with the C++ backend through REST API endpoints. The ProcessManager coordinates process operations and provides access to scheduling and memory-management functionality.

## Object-Oriented Design

KerNex incorporates key object-oriented programming principles and design patterns:

- **Encapsulation:** Keeps process and system state controlled within their respective classes.
- **Inheritance:** Supports reusable class structures.
- **Polymorphism:** Allows different algorithm implementations to share common interfaces.
- **Strategy Pattern:** Enables different scheduling and allocation strategies.
- **Factory Pattern:** Supports object creation through a common interface.
- **Template Method Pattern:** Provides reusable algorithm execution structures.

## Technologies Used

| Component | Technology |
|---|---|
| Backend | C++17 |
| Frontend | HTML, CSS, JavaScript |
| Communication | REST API |
| HTTP Server | cpp-httplib |
| Concurrency | C++ Mutex |
| Build | g++ |

## Getting Started

### Prerequisites

- C++17-compatible compiler
- g++
- Git
- Internet connection for the initial `cpp-httplib` download

### Installation and Execution

Run the following commands from the project root directory.

**1. Download the HTTP library**

```bash
curl -L -o backend/httplib.h https://raw.githubusercontent.com/yhirose/cpp-httplib/v0.18.3/httplib.h
```

**2. Compile the backend**

```bash
g++ -std=c++17 -pthread backend/main.cpp -o smartos
```

For MinGW on Windows, include the Winsock library:

```bash
g++ -std=c++17 -pthread backend/main.cpp -o smartos -lws2_32
```

**3. Start the simulator**

```bash
./smartos
```

**4. Open the dashboard**

Navigate to:

```text
http://localhost:8080
```

## Supported Algorithms

| Category | Algorithms |
|---|---|
| CPU Scheduling | FCFS, SJF, Priority, Round Robin |
| Memory Allocation | First Fit, Best Fit, Worst Fit |
| Page Replacement | FIFO, LRU |

## Current Limitations

- Process and memory state is maintained in memory.
- All simulated state resets when the application restarts.
- The simulator demonstrates OS concepts; it does not interact with the host operating system's actual process scheduler or physical memory.

## Project Objective

KerNex aims to make operating system concepts easier to understand through practical simulation and an interactive interface. It brings together C++ programming, object-oriented design, concurrency, scheduling algorithms, and frontend-backend communication in one project.

---

**KerNex — Exploring the core concepts of operating systems through simulation.**