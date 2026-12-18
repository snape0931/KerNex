
#include <iostream>
#include "ProcessManager.h"

using namespace std;

ProcessManager::ProcessManager() {
    nextPID = 101;
}

int ProcessManager::createProcess(string name, int priority,
                                  int arrivalTime, int burstTime) {

    Process newProcess(nextPID, name, priority,
                       arrivalTime, burstTime);

    processes.push_back(newProcess);

    cout << "Process created successfully! PID: "
         << nextPID << endl;

    return nextPID++;
}

void ProcessManager::listProcesses() const {

    cout << "\n===== Process List =====\n";

    if (processes.empty()) {
        cout << "No processes available.\n";
        return;
    }

    for (size_t i = 0; i < processes.size(); i++) {

        cout << "\nPID: " << processes[i].getPID();
        cout << "\nName: " << processes[i].getName();
        cout << "\nPriority: " << processes[i].getPriority();
        cout << "\nBurst Time: " << processes[i].getBurstTime();
        cout << "\nRemaining Time: "
             << processes[i].getRemainingTime();

        cout << "\nState: ";

        switch (processes[i].getState()) {
            case ProcessState::NEW: cout << "NEW"; break;
            case ProcessState::READY: cout << "READY"; break;
            case ProcessState::RUNNING: cout << "RUNNING"; break;
            case ProcessState::WAITING: cout << "WAITING"; break;
            case ProcessState::TERMINATED: cout << "TERMINATED"; break;
        }

        cout << "\n-----------------------\n";
    }
}

bool ProcessManager::terminateProcess(int pid) {

    for (size_t i = 0; i < processes.size(); i++) {

        if (processes[i].getPID() == pid) {

            if (processes[i].isCompleted()) {
                cout << "Process already terminated.\n";
                return false;
            }

            processes[i].setState(ProcessState::TERMINATED);

            cout << "Process " << pid
                 << " terminated successfully.\n";

            return true;
        }
    }

    cout << "Process with PID " << pid
         << " not found.\n";

    return false;
}

vector<Process>& ProcessManager::getProcesses() {
    return processes;
}
