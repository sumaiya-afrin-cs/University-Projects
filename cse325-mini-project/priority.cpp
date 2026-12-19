#include "scheduling.h"
#include <deque>

Schedule priorityScheduling(const std::vector<Process>& p, int quantum) {
    Schedule chart;
    std::deque<int> ready;
    int count = static_cast<int>(p.size());
    std::vector<int> remaining;
    std::vector<int> turn(count, 0);

    for (const Process& process : p) {
        remaining.push_back(process.burst);
    }

    int current = -1;
    int expired = -1;
    int finished = 0;

    for (int time = 0; finished < count; time++) {
        for (int i = 0; i < count; i++) {
            if (p[i].arrival == time) {
                ready.push_back(i);
            }
        }

        if (expired != -1) {
            ready.push_back(expired);
            expired = -1;
        }

        auto best = ready.end();

        for (auto it = ready.begin(); it != ready.end(); ++it) {
            if (best == ready.end() || p[*it].priority < p[*best].priority) {
                best = it;
            }
        }

        if (best != ready.end() &&
            (current == -1 || p[*best].priority < p[current].priority)) {
            int next = *best;
            ready.erase(best);

            if (current != -1) {
                ready.push_front(current);
            }
            current = next;
        }

        addBlock(chart, current, time, time + 1);

        if (current == -1) {
            continue;
        }

        remaining[current]--;
        turn[current]++;

        if (remaining[current] == 0) {
            finished++;
            current = -1;
        } else if (turn[current] == quantum) {
            turn[current] = 0;
            expired = current;
            current = -1;
        }
    }

    return chart;
}
