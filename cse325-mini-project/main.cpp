#include "scheduling.h"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

const string names[] = {
    "First-Come, First-Served (FCFS)",
    "Preemptive Shortest Job First (SJF)",
    "Round Robin (RR)",
    "Priority Scheduling"
};

int readInt(const string& prompt, int low, int high) {
    while (true) {
        cout << prompt;

        string line;
        if (!getline(cin, line)) {
            exit(0);
        }

        istringstream input(line);
        int value;
        char extra;

        if (input >> value && !(input >> extra) &&
            value >= low && value <= high) {
            return value;
        }

        cout << "Enter a whole number from " << low << " to " << high << ".\n";
    }
}

string label(int process) {
    return process == -1 ? "IDLE" : "P" + to_string(process + 1);
}

vector<int> waitingTimes(const vector<Process>& p, const Schedule& chart) {
    vector<int> earlierCpu(p.size(), 0);
    vector<int> waiting(p.size(), 0);

    for (const Block& block : chart) {
        int i = block.process;

        if (i != -1) {
            waiting[i] = block.start - earlierCpu[i] - p[i].arrival;
            earlierCpu[i] += block.end - block.start;
        }
    }

    return waiting;
}

int sum(const vector<int>& values) {
    int total = 0;

    for (int value : values) {
        total += value;
    }

    return total;
}

void printGantt(const Schedule& chart) {
    cout << "\nGantt Chart (ms)\n";

    for (size_t first = 0; first < chart.size(); first += 8) {
        size_t end = min(first + 8, chart.size());

        for (size_t i = first; i < end; i++) {
            cout << "| " << left << setw(7) << label(chart[i].process);
        }
        cout << "|\n";

        for (size_t i = first; i < end; i++) {
            cout << left << setw(9) << chart[i].start;
        }
        cout << chart[end - 1].end << '\n';
    }
}

void printResult(int algorithm, const vector<Process>& p, const Schedule& chart) {
    vector<int> waits = waitingTimes(p, chart);
    vector<int> turnaround;
    bool showPriority = algorithm == 3;

    cout << "\n=== " << names[algorithm] << " ===\n";
    printGantt(chart);

    cout << "\nProcess Results (ms)\n"
         << left << setw(10) << "Process" << setw(10) << "Arrival"
         << setw(10) << "Burst";

    if (showPriority) {
        cout << setw(10) << "Priority";
    }
    cout << setw(10) << "Waiting" << "Turnaround\n";

    int count = static_cast<int>(p.size());

    for (int i = 0; i < count; i++) {
        turnaround.push_back(waits[i] + p[i].burst);

        cout << left << setw(10) << label(i) << setw(10) << p[i].arrival
             << setw(10) << p[i].burst;

        if (showPriority) {
            cout << setw(10) << p[i].priority;
        }
        cout << setw(10) << waits[i] << turnaround[i] << '\n';
    }

    cout << fixed << setprecision(2)
         << "\nAverage Waiting Time: " << double(sum(waits)) / count << " ms\n"
         << "Average Turnaround Time: " << double(sum(turnaround)) / count << " ms\n";
}

void compare(const vector<Process>& p, int quantum) {
    int totals[] = {
        sum(waitingTimes(p, fcfs(p))),
        sum(waitingTimes(p, sjf(p))),
        sum(waitingTimes(p, roundRobin(p, quantum))),
        sum(waitingTimes(p, priorityScheduling(p, quantum)))
    };

    int best = *min_element(totals, totals + 4);

    cout << "\n=== Algorithm Comparison ===\n"
         << left << setw(39) << "Algorithm" << "Average Waiting Time (ms)\n"
         << fixed << setprecision(2);

    for (int i = 0; i < 4; i++) {
        cout << setw(39) << names[i] << double(totals[i]) / p.size() << '\n';
    }

    cout << "\nLowest average waiting time for this input:\n";

    for (int i = 0; i < 4; i++) {
        if (totals[i] == best) {
            cout << names[i] << '\n';
        }
    }
}

int main() {
    vector<Process> p;
    cout << "=== CPU Scheduling Algorithm Simulator and Evaluator ===\n";

    while (true) {
        cout << "\n1. Enter or update processes\n"
             << "2. Run FCFS\n3. Run Preemptive SJF\n4. Run Round Robin\n"
             << "5. Run Priority Scheduling\n6. Compare all algorithms\n0. Exit\n";

        int choice = readInt("Choose an option: ", 0, 6);

        if (choice == 0) {
            break;
        }

        if (choice == 1) {
            int count = readInt("Number of processes: ", 1, 100);
            p.clear();
            cout << "A smaller priority number means higher priority.\n";

            for (int i = 0; i < count; i++) {
                cout << "\n" << label(i) << '\n';
                int arrival = readInt("Arrival time (ms): ", 0, 100000);
                int burst = readInt("Burst time (ms): ", 1, 1000);
                int priority = readInt("Priority: ", 0, 100000);
                p.push_back({arrival, burst, priority});
            }
            continue;
        }

        if (p.empty()) {
            cout << "Enter processes using option 1 first.\n";
            continue;
        }

        if (choice == 2) {
            printResult(0, p, fcfs(p));
        } else if (choice == 3) {
            printResult(1, p, sjf(p));
        } else {
            int quantum = readInt("Time quantum (ms): ", 1, 100000);

            if (choice == 4) {
                printResult(2, p, roundRobin(p, quantum));
            } else if (choice == 5) {
                printResult(3, p, priorityScheduling(p, quantum));
            } else {
                compare(p, quantum);
            }
        }
    }

    cout << "Goodbye.\n";
}
