# KerNex
C++17 operating system simulator with a web dashboard.

## Run (from this folder)
    curl -L -o backend/httplib.h https://raw.githubusercontent.com/yhirose/cpp-httplib/v0.18.3/httplib.h
    g++ -std=c++17 -pthread backend/main.cpp -o kernex     # MinGW: add -lws2_32
    ./kernex
Open http://localhost:8080

## Design
Browser -> REST API -> ProcessManager (mutex) -> Scheduler / Memory
- OOP: encapsulation, inheritance, polymorphism; Strategy, Factory, Template Method
- OS: FCFS, SJF, SRTF, Priority, Round Robin, First/Best/Worst Fit, FIFO/LRU
- Process data persists between restarts.

## Features
- Process table saved to `processes.txt`
- FCFS, SJF, SRTF, Priority, Round Robin
- Memory fit strategies and FIFO/LRU page replacement

## Test
    g++ -std=c++17 tests/test.cpp -o test.exe -static
    ./test.exe

## Architecture
```mermaid
flowchart LR
  UI[Dashboard] -->|REST| API[C++ server] --> PM[ProcessManager] --> S[Schedulers]
  API --> M[Memory algorithms]
  PM --> F[(processes.txt)]
```

## Limits
CPU and memory percentages and the chart are simulated.

