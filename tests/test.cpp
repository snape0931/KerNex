#include <cassert>
#include <iostream>
#include "../backend/Memory.hpp"
#include "../backend/Scheduler.hpp"

int main() {
    std::vector<Process> jobs{{101,"A",2,0,8,8,"NEW"},{102,"B",1,1,5,5,"NEW"},{103,"C",3,2,12,12,"NEW"},{104,"D",2,3,6,6,"NEW"}};
    auto avgWait = [&](const std::string& algo) {
        auto segs = makeScheduler(algo, 3)->run(jobs);
        double total = 0;
        for (auto& j : jobs) {
            int done = 0;
            for (auto& s : segs) if (s.pid == j.pid) done = s.end;
            total += done - j.arrival - j.burst;
        }
        return total / jobs.size();
    };
    assert(avgWait("FCFS") == 10.0);
    assert(avgWait("SRTF") == 7.75);
    assert(avgWait("RR") == 14.75);
    assert(chooseHole({100,500,200,300,600}, 212, "first") == 1);
    assert(chooseHole({100,500,200,300,600}, 212, "best") == 3);
    assert(chooseHole({100,500,200,300,600}, 212, "worst") == 4);
    assert(pageFaults({1,2,1,3,1}, 2, true) == 3);
    assert(pageFaults({1,2,1,3,1}, 2, false) == 4);
    std::cout << "All tests passed\n";
}
