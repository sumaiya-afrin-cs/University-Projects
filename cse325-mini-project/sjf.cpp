
#include "scheduling.h"

Schedule sjf(const std::vector<Process>& p) {
    Schedule chart;
    int count = static_cast<int>(p.size());
    std::vector<int> remaining;

    for (const Process& process : p) {
        remaining.push_back(process.burst);
    }

    int finished = 0;
    int current = -1;

    for (int time = 0; finished < count; time++) {
        int best = current;

        for (int i = 0; i < count; i++) {
            if (p[i].arrival > time || remaining[i] == 0) {
                continue;
            }

            if (best == -1 || remaining[i] < remaining[best] ||
                (best != current && remaining[i] == remaining[best] &&
                 p[i].arrival < p[best].arrival)) {
                best = i;
            }
        }

        addBlock(chart, best, time, time + 1);
        current = best;

        if (current != -1) {
            remaining[current]--;

            if (remaining[current] == 0) {
                finished++;
                current = -1;
            }
        }
    }

    return chart;
}
