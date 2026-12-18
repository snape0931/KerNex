
#include <iostream>
#include "ProcessManager.h"
#include "CPUScheduler.h"

using namespace std;

int main() {

    ProcessManager manager;
    CPUScheduler scheduler;

    cout << "\n========== SmartOS ==========\n";
    cout << "   Process Management System\n";
    cout << "=============================\n";

    manager.createProcess("Chrome", 2, 0, 8);
    manager.createProcess("Spotify", 1, 1, 5);
    manager.createProcess("VS Code", 3, 2, 12);
    manager.createProcess("Discord", 2, 3, 6);

    cout << "\nBefore Scheduling:";
    manager.listProcesses();

    scheduler.executeFCFS(manager.getProcesses());

    cout << "\nAfter Scheduling:";
    manager.listProcesses();

    cout << "\nSmartOS simulation completed.\n";

    return 0;
}
