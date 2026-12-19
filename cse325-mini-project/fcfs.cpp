#include "scheduling.h"

Schedule fcfs(const std::vector<Process>& p) {
    Schedule chart;
    int count = static_cast<int>(p.size());
    std::vector<int> order;

    for (int i = 0; i < count; i++) {
        order.push_back(i);
    }

    std::stable_sort(order.begin(), order.end(), [&p](int a, int b) {
        return p[a].arrival < p[b].arrival;
    });

    int time = 0;

    for (int i : order) {
        if (time < p[i].arrival) {
            addBlock(chart, -1, time, p[i].arrival);
            time = p[i].arrival;
        }

        addBlock(chart, i, time, time + p[i].burst);
        time += p[i].burst;
    }

    return chart;
}
