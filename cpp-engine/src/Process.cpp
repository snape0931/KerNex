
#include "Process.h"

// Constructor
Process::Process(int pid, std::string name, int priority,
                 int arrivalTime, int burstTime)
    : pid(pid),
      name(name),
      priority(priority),
      arrivalTime(arrivalTime),
      burstTime(burstTime),
      remainingTime(burstTime),
      state(ProcessState::NEW) {
}

// Getters
int Process::getPID() const {
    return pid;
}

std::string Process::getName() const {
    return name;
}

int Process::getPriority() const {
    return priority;
}

int Process::getArrivalTime() const {
    return arrivalTime;
}

int Process::getBurstTime() const {
    return burstTime;
}

int Process::getRemainingTime() const {
    return remainingTime;
}

ProcessState Process::getState() const {
    return state;
}

// Change process state
void Process::setState(ProcessState newState) {
    state = newState;
}

// Simulate CPU execution
void Process::execute(int time) {
    if (state != ProcessState::RUNNING || time <= 0) {
        return;
    }

    remainingTime -= time;

    if (remainingTime <= 0) {
        remainingTime = 0;
        state = ProcessState::TERMINATED;
    }
}

// Check whether process is completed
bool Process::isCompleted() const {
    return state == ProcessState::TERMINATED;
}
