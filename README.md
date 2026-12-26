# SmartOS
C++17 operating system simulator with a web dashboard.

## Run (from this folder)
    curl -L -o backend/httplib.h https://raw.githubusercontent.com/yhirose/cpp-httplib/v0.18.3/httplib.h
    g++ -std=c++17 -pthread backend/main.cpp -o smartos     # MinGW: add -lws2_32
    ./smartos
Open http://localhost:8080

## Design
Browser -> REST API -> ProcessManager (mutex) -> Scheduler / Memory
- OOP: encapsulation, inheritance, polymorphism; Strategy, Factory, Template Method
- OS: FCFS, SJF, Priority, Round Robin, First/Best/Worst Fit, FIFO/LRU
- State is in memory and resets on restart.
