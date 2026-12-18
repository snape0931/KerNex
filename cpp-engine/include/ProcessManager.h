
#ifndef PROCESS_MANAGER_H
#define PROCESS_MANAGER_H

#include <vector>
#include <string>
#include "Process.h"

class ProcessManager {

private:
    std::vector<Process> processes;
    int nextPID;

public:
    ProcessManager();

    int createProcess(std::string name, int priority,
                      int arrivalTime, int burstTime);

    void listProcesses() const;

    bool terminateProcess(int pid);

    std::vector<Process>& getProcesses();
};

#endif
