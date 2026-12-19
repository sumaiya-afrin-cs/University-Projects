#include "scheduling.h"
#include <queue>

Schedule roundRobin(const std::vector<Process>& p, int quantum) {
    Schedule chart;
    std::queue<int> ready;
    int count = static_cast<int>(p.size());
    std::vector<int> remaining;

    for (const Process& process : p) {
        remaining.push_back(process.burst);
    }

    int current = -1;
    int expired = -1;
    int turn = 0;
    int finished = 0;

    for (int time = 0; finished < count; time++) {
        for (int i = 0; i < count; i++) {
            if (p[i].arrival == time) {
                ready.push(i);
            }
        }

        if (expired != -1) {
            ready.push(expired);
            expired = -1;
        }

        if (current == -1 && !ready.empty()) {
            current = ready.front();
            ready.pop();
            turn = 0;
        }

        if (current == -1) {
            addBlock(chart, -1, time, time + 1);
            continue;
        }

        addBlock(chart, current, time, time + 1, turn > 0);
        remaining[current]--;
        turn++;

        if (remaining[current] == 0) {
            finished++;
            current = -1;
        } else if (turn == quantum) {
            expired = current;
            current = -1;
        }
    }

    return chart;
}
