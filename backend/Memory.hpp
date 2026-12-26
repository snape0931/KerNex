#pragma once
#include <algorithm>
#include <list>
#include <string>
#include <vector>

// Contiguous allocation: returns the chosen hole index, or -1.
inline int chooseHole(const std::vector<int>& holes, int size, const std::string& fit) {
    int best = -1;
    for (int i = 0; i < (int)holes.size(); ++i) {
        if (holes[i] < size) continue;
        if (best < 0 || (fit == "best" && holes[i] < holes[best]) || (fit == "worst" && holes[i] > holes[best])) best = i;
        if (fit == "first") break;
    }
    return best;
}

// Page replacement: returns the number of page faults (FIFO or LRU).
inline int pageFaults(const std::vector<int>& refs, size_t frames, bool lru) {
    std::list<int> q;
    int faults = 0;
    for (int page : refs) {
        auto it = std::find(q.begin(), q.end(), page);
        if (it != q.end()) { if (lru) q.splice(q.end(), q, it); continue; }
        ++faults;
        if (q.size() == frames) q.pop_front();
        q.push_back(page);
    }
    return faults;
}
