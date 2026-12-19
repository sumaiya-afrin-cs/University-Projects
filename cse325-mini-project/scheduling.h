#ifndef SCHEDULING_H
#define SCHEDULING_H

#include <algorithm>
#include <vector>

struct Process {
    int arrival, burst, priority;
};

struct Block {
    int process, start, end;
};

using Schedule = std::vector<Block>;

inline void addBlock(Schedule& chart, int process, int start, int end,
                     bool join = true) {
    if (join && !chart.empty() && chart.back().process == process) {
        chart.back().end = end;
    } else {
        chart.push_back({process, start, end});
    }
}

Schedule fcfs(const std::vector<Process>& p);
Schedule sjf(const std::vector<Process>& p);
Schedule roundRobin(const std::vector<Process>& p, int quantum);
Schedule priorityScheduling(const std::vector<Process>& p, int quantum);

#endif
