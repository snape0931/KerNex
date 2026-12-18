
#ifndef CPU_SCHEDULER_H
#define CPU_SCHEDULER_H

#include <vector>
#include "Process.h"

class CPUScheduler {
public:
    void executeFCFS(std::vector<Process>& processes);
};

#endif
