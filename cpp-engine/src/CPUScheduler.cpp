
#include <iostream>
#include <algorithm>
#include "CPUScheduler.h"

using namespace std;

void CPUScheduler::executeFCFS(vector<Process>& processes) {

    sort(processes.begin(), processes.end(),
        [](const Process& a, const Process& b) {
            return a.getArrivalTime() < b.getArrivalTime();
        });

    int currentTime = 0;

    cout << "\n========== FCFS SCHEDULING ==========\n";

    for (size_t i = 0; i < processes.size(); i++) {

        Process& p = processes[i];

        if (p.isCompleted()) {
            continue;
        }

        if (currentTime < p.getArrivalTime()) {
            currentTime = p.getArrivalTime();
        }

        p.setState(ProcessState::READY);
        p.setState(ProcessState::RUNNING);

        int startTime = currentTime;

        cout << "\nExecuting: " << p.getName()
             << " (PID: " << p.getPID() << ")\n";

        currentTime += p.getRemainingTime();

        p.execute(p.getRemainingTime());

        cout << "Start Time: " << startTime;
        cout << "\nCompletion Time: " << currentTime;
        cout << "\nTurnaround Time: "
             << currentTime - p.getArrivalTime();
        cout << "\nWaiting Time: "
             << startTime - p.getArrivalTime() << "\n";
    }

    cout << "\nFCFS Scheduling Completed.\n";
}

