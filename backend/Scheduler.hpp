#pragma once
#include <algorithm>
#include <deque>
#include <memory>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

struct Process { int pid; std::string name; int priority, arrival, burst, remaining; std::string state; };
struct Segment { int pid, start, end; };

class Scheduler {                       // Strategy pattern
public:
    virtual ~Scheduler() = default;
    virtual std::vector<Segment> run(std::vector<Process> jobs) const = 0;
};

class NonPreemptive : public Scheduler { // Template Method: subclasses only rank jobs
    virtual int key(const Process& p) const = 0;
public:
    std::vector<Segment> run(std::vector<Process> jobs) const override {
        std::vector<Segment> out;
        int time = 0;
        while (!jobs.empty()) {
            auto rank = [&](const Process& p) {
                bool waiting = p.arrival > time;
                return std::make_tuple(waiting ? p.arrival : 0, key(p), p.arrival, p.pid);
            };
            auto it = std::min_element(jobs.begin(), jobs.end(),
                [&](const Process& a, const Process& b) { return rank(a) < rank(b); });
            time = std::max(time, it->arrival);
            out.push_back({it->pid, time, time + it->burst});
            time += it->burst;
            jobs.erase(it);
        }
        return out;
    }
};
class FCFS : public NonPreemptive { int key(const Process& p) const override { return p.arrival; } };
class SJF : public NonPreemptive { int key(const Process& p) const override { return p.burst; } };
class PriorityScheduler : public NonPreemptive { int key(const Process& p) const override { return p.priority; } };

class SRTF : public Scheduler {        // preemptive: re-decides every time unit
public:
    std::vector<Segment> run(std::vector<Process> jobs) const override {
        std::vector<Segment> out;
        for (int time = 0; !jobs.empty(); ++time) {
            auto rank = [&](const Process& p) {
                return std::make_tuple(p.arrival > time, p.remaining, p.arrival, p.pid); };
            auto it = std::min_element(jobs.begin(), jobs.end(),
                [&](const Process& a, const Process& b) { return rank(a) < rank(b); });
            if (it->arrival > time) continue;
            if (!out.empty() && out.back().pid == it->pid && out.back().end == time) ++out.back().end;
            else out.push_back({it->pid, time, time + 1});
            if (--it->remaining == 0) jobs.erase(it);
        }
        return out;
    }
};

class RoundRobin : public Scheduler {
    int quantum;
public:
    explicit RoundRobin(int q) : quantum(q) {}
    std::vector<Segment> run(std::vector<Process> jobs) const override {
        std::sort(jobs.begin(), jobs.end(), [](const Process& a, const Process& b) {
            return std::tie(a.arrival, a.pid) < std::tie(b.arrival, b.pid); });
        std::vector<Segment> out;
        std::deque<Process> queue;
        size_t next = 0;
        int time = 0;
        auto admit = [&] { while (next < jobs.size() && jobs[next].arrival <= time) queue.push_back(jobs[next++]); };
        while (next < jobs.size() || !queue.empty()) {
            admit();
            if (queue.empty()) { time = jobs[next].arrival; continue; }
            Process p = queue.front(); queue.pop_front();
            int slice = std::min(quantum, p.remaining);
            out.push_back({p.pid, time, time + slice});
            time += slice; p.remaining -= slice;
            admit();
            if (p.remaining > 0) queue.push_back(p);
        }
        return out;
    }
};

inline std::unique_ptr<Scheduler> makeScheduler(const std::string& a, int q) { // Factory
    if (a == "FCFS") return std::make_unique<FCFS>();
    if (a == "SJF") return std::make_unique<SJF>();
    if (a == "PRIORITY") return std::make_unique<PriorityScheduler>();
    if (a == "SRTF") return std::make_unique<SRTF>();
    if (a == "RR") return std::make_unique<RoundRobin>(q);
    throw std::invalid_argument("Unknown algorithm");
}
