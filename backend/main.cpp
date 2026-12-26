#include <fstream>
#include <map>
#include <mutex>
#include <sstream>
#include "httplib.h"
#include "Memory.hpp"
#include "Scheduler.hpp"

static std::string quote(const std::string& s) {
    std::string o = "\"";
    for (char c : s) {
        if (c == '"' || c == '\\') o += '\\';
        if ((unsigned char)c >= 32) o += c;
    }
    return o + "\"";
}

class ProcessManager {                  // Encapsulates the process table; thread-safe
    std::map<int, Process> table;
    int nextPid = 101;
    std::mutex m;
    void save() {
        std::ofstream f("processes.txt");
        for (auto& [id, p] : table)
            f << id << ' ' << p.priority << ' ' << p.arrival << ' ' << p.burst << ' ' << p.remaining << ' ' << p.state << ' ' << p.name << '\n';
    }
    void load() {
        std::ifstream f("processes.txt");
        Process p;
        while (f >> p.pid >> p.priority >> p.arrival >> p.burst >> p.remaining >> p.state && std::getline(f >> std::ws, p.name)) {
            table[p.pid] = p;
            nextPid = std::max(nextPid, p.pid + 1);
        }
    }
    void addUnlocked(const std::string& n, int pr, int ar, int bu) {
        table[nextPid] = {nextPid, n, pr, ar, bu, bu, "NEW"};
        ++nextPid;
    }
    void seed() {
        table.clear(); nextPid = 101;
        addUnlocked("Chrome", 2, 0, 8); addUnlocked("Spotify", 1, 1, 5);
        addUnlocked("VS Code", 3, 2, 12); addUnlocked("Discord", 2, 3, 6);
    }
public:
    ProcessManager() { load(); if (table.empty()) seed(); }
    void reset() { std::lock_guard<std::mutex> l(m); seed(); save(); }
    void add(const std::string& n, int pr, int ar, int bu) { std::lock_guard<std::mutex> l(m); addUnlocked(n, pr, ar, bu); save(); }
    void terminate(int pid) {
        std::lock_guard<std::mutex> l(m);
        auto& p = table.at(pid);
        p.state = "TERMINATED"; p.remaining = 0;
        save();
    }
    std::string list() {
        std::lock_guard<std::mutex> l(m);
        std::ostringstream o; o << '[';
        const char* sep = "";
        for (auto& [id, p] : table) {
            o << sep << "{\"pid\":" << id << ",\"name\":" << quote(p.name) << ",\"priority\":" << p.priority
              << ",\"arrival\":" << p.arrival << ",\"burst\":" << p.burst << ",\"remaining\":" << p.remaining
              << ",\"state\":" << quote(p.state) << '}';
            sep = ",";
        }
        o << ']';
        return o.str();
    }
    std::string schedule(const Scheduler& s) {
        std::lock_guard<std::mutex> l(m);
        std::vector<Process> jobs;
        for (auto& [id, p] : table) if (p.state != "TERMINATED") jobs.push_back(p);
        if (jobs.empty()) throw std::invalid_argument("No active processes. Create one or reset.");
        auto segs = s.run(jobs);
        std::ostringstream g, r;
        const char* sep = "";
        for (auto& x : segs) {
            g << sep << "{\"name\":" << quote(table[x.pid].name) << ",\"start\":" << x.start << ",\"end\":" << x.end << '}';
            sep = ",";
        }
        sep = "";
        for (auto& j : jobs) {
            int first = -1, done = 0;
            for (auto& x : segs) if (x.pid == j.pid) { if (first < 0) first = x.start; done = x.end; }
            int turn = done - j.arrival;
            r << sep << "{\"name\":" << quote(j.name) << ",\"start\":" << first << ",\"completion\":" << done
              << ",\"waiting\":" << turn - j.burst << ",\"turnaround\":" << turn << '}';
            sep = ",";
            table[j.pid].state = "TERMINATED"; table[j.pid].remaining = 0;
        }
        save();
        return "{\"total\":" + std::to_string(segs.back().end) + ",\"segments\":[" + g.str() + "],\"results\":[" + r.str() + "]}";
    }
};

static int num(const httplib::Request& q, const char* k, int lo, int hi) {
    int v = std::stoi(q.get_param_value(k));
    if (v < lo || v > hi) throw std::invalid_argument(std::string(k) + " is out of range");
    return v;
}

int main() {
    ProcessManager pm;
    httplib::Server app;
    auto json = [](httplib::Response& res, const std::string& body) { res.set_content(body, "application/json"); };
    app.set_exception_handler([](const httplib::Request&, httplib::Response& res, std::exception_ptr e) {
        res.status = 400;
        try { std::rethrow_exception(e); }
        catch (const std::exception& x) { res.set_content(x.what(), "text/plain"); }
    });
    app.Get("/api/processes", [&](const auto&, auto& res) { json(res, pm.list()); });
    app.Post("/api/processes", [&](const auto& q, auto& res) {
        auto name = q.get_param_value("name");
        if (name.empty() || name.size() > 96 || name.find_first_of("\r\n") != std::string::npos) throw std::invalid_argument("Invalid name");
        pm.add(name, num(q, "priority", 1, 10), num(q, "arrival", 0, 100000), num(q, "burst", 1, 10000));
        json(res, pm.list());
    });
    app.Post("/api/terminate", [&](const auto& q, auto& res) { pm.terminate(num(q, "pid", 1, 1000000)); json(res, pm.list()); });
    app.Post("/api/reset", [&](const auto&, auto& res) { pm.reset(); json(res, pm.list()); });
    app.Post("/api/schedule", [&](const auto& q, auto& res) {
        auto s = makeScheduler(q.get_param_value("algorithm"), num(q, "quantum", 1, 1000));
        json(res, pm.schedule(*s));
    });
    app.Get("/api/memory/fit", [&](const auto& q, auto& res) { // ?size=212&fit=best
        std::vector<int> holes{100, 500, 200, 300, 600};
        json(res, "{\"hole\":" + std::to_string(chooseHole(holes, num(q, "size", 1, 100000), q.get_param_value("fit"))) + "}");
    });
    app.Get("/api/memory/pages", [&](const auto& q, auto& res) { // ?refs=1,2,3&frames=3&algo=lru
        std::stringstream in(q.get_param_value("refs"));
        std::vector<int> refs;
        for (std::string t; std::getline(in, t, ',');) refs.push_back(std::stoi(t));
        int f = pageFaults(refs, num(q, "frames", 1, 100), q.get_param_value("algo") == "lru");
        json(res, "{\"faults\":" + std::to_string(f) + "}");
    });
    app.set_mount_point("/", "./frontend");
    app.listen("127.0.0.1", 8080);
}
