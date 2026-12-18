
#ifndef PROCESS_H
#define PROCESS_H

#include <string>
#include "ProcessState.h"

class Process {
private:
    int pid;
    std::string name;
    int priority;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    ProcessState state;

public:
    Process(int pid, std::string name, int priority,
            int arrivalTime, int burstTime);

    int getPID() const;
    std::string getName() const;
    int getPriority() const;
    int getArrivalTime() const;
    int getBurstTime() const;
    int getRemainingTime() const;
    ProcessState getState() const;

    void setState(ProcessState newState);
    void execute(int time);
    bool isCompleted() const;
};

#endif
