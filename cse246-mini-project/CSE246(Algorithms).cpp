#include <bits/stdc++.h>
using namespace std;

const int MAX_ACTIVITIES = 10;
const int MAX_PLANS = 1024;  // 2^10 possible subsets
const int PAGE_SIZE = 8;

struct Activity {
    string name;
    int start;
    int finish;
    bool required;
    int importance;
};

struct Plan {
    bool selected[MAX_ACTIVITIES];
    int count;
    int score;
};

Activity activities[MAX_ACTIVITIES];
Activity temporary[MAX_ACTIVITIES];
Plan plans[MAX_PLANS];

int options[MAX_ACTIVITIES];
int blockedBy[MAX_ACTIVITIES];
int optionCount = 0;
int planCount = 0;

int readNumber(string prompt, int minimum, int maximum) {
    while (true) {
        cout << prompt;
        string input;
        if (!getline(cin, input)) {
            return -1;
        }

        int number = 0;
        bool valid = !input.empty();

        for (char digit : input) {
            if (digit < '0' || digit > '9') {
                valid = false;
                break;
            }

            number = number * 10 + (digit - '0');
            if (number > maximum) {
                valid = false;
                break;
            }
        }

        if (valid && number >= minimum) {
            return number;
        }

        cout << "Enter a whole number from " << minimum
             << " to " << maximum << ".\n";
    }
}

int toMinutes(int time) {
    return (time / 100) * 60 + time % 100;
}

int readTime(string prompt, int earliest, int latest) {
    while (true) {
        int time = readNumber(prompt, 0, 2359);
        if (time == -1) {
            return -1;
        }

        int minutes = toMinutes(time);
        if (time % 100 >= 60) {
            cout << "Enter a valid time, such as 930 or 1430.\n";
        } else if (minutes < earliest) {
            cout << "Finish time must be later than start time.\n";
        } else if (minutes > latest) {
            cout << "Choose an earlier start so the activity can finish today.\n";
        } else {
            return minutes;
        }
    }
}

bool enterTimes(int i) {
    int start = readTime("Start time (e.g. 930): ", 0, 1438);
    if (start == -1) {
        return false;
    }

    int finish = readTime("Finish time (e.g. 1100): ", start + 1, 1439);
    if (finish == -1) {
        return false;
    }

    activities[i].start = start;
    activities[i].finish = finish;
    return true;
}

void printTime(int minutes) {
    cout << setfill('0') << setw(2) << minutes / 60
         << ':' << setw(2) << minutes % 60 << setfill(' ');
}

void printActivity(int i) {
    printTime(activities[i].start);
    cout << '-';
    printTime(activities[i].finish);
    cout << "  " << activities[i].name;

    if (activities[i].required) {
        cout << " [Required]\n";
    } else {
        cout << " [Importance " << activities[i].importance << "/5]\n";
    }
}

bool overlaps(int first, int second) {
    return activities[first].start < activities[second].finish &&
           activities[second].start < activities[first].finish;
}

int loadSampleDay() {
    cout << "\nSAMPLE DAY\n";
    cout << "You have a required lab today and a quiz tomorrow.\n";
    cout << "Which activities should you attend after your lab?\n";

    activities[0] = {"CSE246 Lab", toMinutes(1300), toMinutes(1400), true, 0};
    activities[1] = {"Career Workshop", toMinutes(1330), toMinutes(1430), false, 3};
    activities[2] = {"Quiz Review", toMinutes(1400), toMinutes(1600), false, 5};
    activities[3] = {"Group Study", toMinutes(1400), toMinutes(1500), false, 2};
    activities[4] = {"Programming Club", toMinutes(1500), toMinutes(1600), false, 2};

    return 5;
}

int enterActivities() {
    int n = readNumber("How many activities? (1-10): ", 1, MAX_ACTIVITIES);
    if (n == -1) {
        return 0;
    }

    for (int i = 0; i < n; i++) {
        cout << "\nActivity " << i + 1 << '\n';

        do {
            cout << "Name: ";
            if (!getline(cin, activities[i].name)) {
                return 0;
            }
        } while (activities[i].name.find_first_not_of(" \t") == string::npos);

        if (!enterTimes(i)) {
            return 0;
        }

        int type = readNumber("1. Required  2. Optional: ", 1, 2);
        if (type == -1) {
            return 0;
        }

        activities[i].required = (type == 1);
        activities[i].importance = 0;

        if (type == 2) {
            int importance = readNumber("Importance (1 = low, 5 = high): ", 1, 5);
            if (importance == -1) {
                return 0;
            }
            activities[i].importance = importance;
        }
    }

    return n;
}

bool resolveRequiredConflicts(int n) {
    while (true) {
        int first = -1;
        int second = -1;

        for (int i = 0; i < n && first == -1; i++) {
            if (!activities[i].required) {
                continue;
            }

            for (int j = i + 1; j < n; j++) {
                if (activities[j].required && overlaps(i, j)) {
                    first = i;
                    second = j;
                    break;
                }
            }
        }

        if (first == -1) {
            return true;
        }

        cout << "\nTWO REQUIRED ACTIVITIES OVERLAP\n";
        printActivity(first);
        printActivity(second);

        cout << "\n1. Change the time for " << activities[first].name << '\n';
        cout << "2. Change the time for " << activities[second].name << '\n';
        cout << "3. Make " << activities[first].name << " optional\n";
        cout << "4. Make " << activities[second].name << " optional\n";

        int choice = readNumber("How do you want to fix this? ", 1, 4);
        if (choice == -1) {
            return false;
        }

        int i = second;
        if (choice == 1 || choice == 3) {
            i = first;
        }

        if (choice <= 2) {
            cout << "Enter the new time for " << activities[i].name << ".\n";
            if (!enterTimes(i)) {
                return false;
            }
        } else {
            int importance = readNumber("Importance (1-5): ", 1, 5);
            if (importance == -1) {
                return false;
            }

            activities[i].required = false;
            activities[i].importance = importance;
        }
    }
}

// Merge Sort orders activities by finish time.
void mergeSort(int left, int right) {
    if (left >= right) {
        return;
    }

    int middle = (left + right) / 2;
    mergeSort(left, middle);
    mergeSort(middle + 1, right);

    int first = left;
    int second = middle + 1;
    int position = left;

    while (first <= middle && second <= right) {
        if (activities[first].finish <= activities[second].finish) {
            temporary[position++] = activities[first++];
        } else {
            temporary[position++] = activities[second++];
        }
    }

    while (first <= middle) {
        temporary[position++] = activities[first++];
    }

    while (second <= right) {
        temporary[position++] = activities[second++];
    }

    for (int i = left; i <= right; i++) {
        activities[i] = temporary[i];
    }
}

void prepareActivities(int n) {
    mergeSort(0, n - 1);
    optionCount = 0;

    for (int i = 0; i < n; i++) {
        blockedBy[i] = -1;
        if (activities[i].required) {
            continue;
        }

        for (int j = 0; j < n; j++) {
            if (activities[j].required && overlaps(i, j)) {
                blockedBy[i] = j;
                break;
            }
        }

        if (blockedBy[i] == -1) {
            options[optionCount++] = i;
        }
    }
}

void showActivities(int n) {
    cout << "\nYOUR ACTIVITIES\n";

    for (int i = 0; i < n; i++) {
        printActivity(i);

        if (blockedBy[i] != -1) {
            cout << "  Clashes with required " << activities[blockedBy[i]].name
                 << " and is left out of every plan.\n";
        }
    }
}

// Greedy Activity Selection finds the largest activity count.
int greedyCount() {
    int count = 0;
    int lastFinish = 0;

    for (int i = 0; i < optionCount; i++) {
        int activity = options[i];
        if (activities[activity].start >= lastFinish) {
            count++;
            lastFinish = activities[activity].finish;
        }
    }

    return count;
}

// Binary Search finds the last earlier option that fits.
int findPrevious(int position) {
    int start = activities[options[position]].start;
    int previous = -1;
    int low = 0;
    int high = position - 1;

    while (low <= high) {
        int middle = (low + high) / 2;

        if (activities[options[middle]].finish <= start) {
            previous = middle;
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }

    return previous;
}

// DP tracks the best score after considering each option.
int highestImportanceDP(bool showSteps) {
    int best[MAX_ACTIVITIES + 1] = {};

    for (int i = 0; i < optionCount; i++) {
        int activity = options[i];
        int previous = findPrevious(i);
        int take = activities[activity].importance + best[previous + 1];
        int skip = best[i];
        best[i + 1] = max(take, skip);

        if (showSteps) {
            cout << activities[activity].name << ": take = " << take
                 << ", skip = " << skip
                 << ", best so far = " << best[i + 1] << '\n';
        }
    }

    return best[optionCount];
}

// Backtracking tries taking and skipping each optional activity.
void buildPlans(int position, int lastFinish, Plan& current) {
    if (position == optionCount) {
        plans[planCount++] = current;
        return;
    }

    int i = options[position];

    if (activities[i].start >= lastFinish) {
        current.selected[i] = true;
        current.count++;
        current.score += activities[i].importance;

        buildPlans(position + 1, activities[i].finish, current);

        current.selected[i] = false;
        current.count--;
        current.score -= activities[i].importance;
    }

    buildPlans(position + 1, lastFinish, current);
}

int highestImportanceBacktracking() {
    planCount = 0;
    Plan current = {};
    buildPlans(0, 0, current);

    int best = 0;
    for (int i = 0; i < planCount; i++) {
        best = max(best, plans[i].score);
    }

    return best;
}

void printPlanChoice(int number, int n, int bestScore, int mostActivities) {
    Plan plan = plans[number];
    cout << number + 1 << ". ";

    if (plan.count == 0) {
        cout << "Keep the day free of optional activities";
    } else {
        bool first = true;

        for (int i = 0; i < n; i++) {
            if (plan.selected[i]) {
                if (!first) {
                    cout << " + ";
                }
                cout << activities[i].name;
                first = false;
            }
        }
    }

    cout << " | Optional activities: " << plan.count
         << " | Points: " << plan.score;

    if (plan.count > 0 && plan.score == bestScore) {
        cout << " [Highest importance]";
    }
    if (plan.count > 0 && plan.count == mostActivities) {
        cout << " [Most activities]";
    }

    cout << '\n';
}

int choosePlan(int n, int bestScore, int mostActivities) {
    int first = 0;

    while (true) {
        int last = min(first + PAGE_SIZE, planCount);

        cout << "\nCHOOSE YOUR PLAN\n";
        cout << "Every plan includes your required activities.\n";
        cout << "Showing plans " << first + 1 << '-' << last
             << " of " << planCount << ".\n\n";

        for (int i = first; i < last; i++) {
            printPlanChoice(i, n, bestScore, mostActivities);
        }

        int choice;
        if (planCount > PAGE_SIZE) {
            choice = readNumber("Enter a plan number, or 0 for the next page: ",
                                0, planCount);
        } else {
            choice = readNumber("Enter a plan number: ", 1, planCount);
        }

        if (choice == -1) {
            return -1;
        }
        if (choice > 0) {
            return choice - 1;
        }

        first = last;
        if (first == planCount) {
            first = 0;
        }
    }
}

void showFinalSchedule(int planNumber, int n) {
    Plan chosen = plans[planNumber];
    cout << "\nYOUR FINAL SCHEDULE - PLAN " << planNumber + 1 << '\n';

    bool hasActivity = false;

    for (int i = 0; i < n; i++) {
        if (activities[i].required || chosen.selected[i]) {
            printActivity(i);
            hasActivity = true;
        }
    }

    if (!hasActivity) {
        cout << "You chose to keep the day free.\n";
    }

    cout << "Optional activities: " << chosen.count
         << " | Total importance: " << chosen.score << '\n';

    cout << "\nACTIVITIES LEFT OUT\n";
    bool skipped = false;

    for (int i = 0; i < n; i++) {
        if (activities[i].required || chosen.selected[i]) {
            continue;
        }

        skipped = true;
        cout << activities[i].name << ": ";

        if (blockedBy[i] != -1) {
            cout << "clashes with required " << activities[blockedBy[i]].name << ".\n";
            continue;
        }

        int conflict = -1;
        for (int j = 0; j < n; j++) {
            if (chosen.selected[j] && overlaps(i, j)) {
                conflict = j;
                break;
            }
        }

        if (conflict == -1) {
            cout << "this time is free in your chosen plan.\n";
        } else {
            cout << "overlaps with " << activities[conflict].name << ".\n";
        }
    }

    if (!skipped) {
        cout << "All your activities fit in this plan.\n";
    }
}

void waitForMenu() {
    cout << "\nPress Enter to return to the main menu...";
    string line;
    getline(cin, line);
}

void runCurrentDayTimings() {
    const int RUNS = 500;
    int backtrackingScore = 0;
    int dpScore = 0;

    // Keep each algorithm call inside its timing loop.
    int (*volatile runBacktracking)() = highestImportanceBacktracking;
    int (*volatile runDP)(bool) = highestImportanceDP;

    auto start = chrono::steady_clock::now();

    for (int i = 0; i < RUNS; i++) {
        backtrackingScore = runBacktracking();
    }

    auto middle = chrono::steady_clock::now();

    for (int i = 0; i < RUNS; i++) {
        dpScore = runDP(false);
    }

    auto finish = chrono::steady_clock::now();

    double backtrackingTime =
        chrono::duration<double, micro>(middle - start).count() / RUNS;
    double dpTime =
        chrono::duration<double, micro>(finish - middle).count() / RUNS;

    cout << "\nTIMINGS FOR THIS DAY\n";
    cout << optionCount << " eligible optional activities | "
         << planCount << " valid plans\n";
    cout << "Average of " << RUNS << " runs, in microseconds.\n";

    cout << fixed << setprecision(3);
    cout << "Backtracking:        score " << backtrackingScore
         << ", " << backtrackingTime << " microseconds\n";
    cout << "Dynamic Programming: score " << dpScore
         << ", " << dpTime << " microseconds\n";
    cout << defaultfloat << setprecision(6);
}

void compareCurrentDay(int n, int chosen) {
    int chosenScore = plans[chosen].score;
    int backtrackingScore = highestImportanceBacktracking();
    int mostActivities = greedyCount();

    cout << "\nCOMPARISON FOR THE DAY YOU JUST PLANNED\n";
    cout << "Your chosen plan scored " << chosenScore << " points.\n";
    cout << "Both algorithms find the highest possible score for this same day.\n";

    cout << "\nBACKTRACKING\n";
    cout << "Found " << planCount << " valid plans. Showing up to "
         << PAGE_SIZE << ":\n";

    for (int i = 0; i < min(planCount, PAGE_SIZE); i++) {
        printPlanChoice(i, n, backtrackingScore, mostActivities);
    }

    cout << "Best score across all plans: " << backtrackingScore << '\n';

    cout << "\nDYNAMIC PROGRAMMING\n";
    cout << "For each activity, it compares the scores for taking and skipping it.\n";

    int dpScore = highestImportanceDP(true);
    cout << "Best score calculated by DP: " << dpScore << '\n';

    if (backtrackingScore == dpScore) {
        cout << "\nBoth methods reached " << dpScore << " points.\n";
    } else {
        cout << "\nThe scores differ. Check the algorithm results.\n";
    }

    runCurrentDayTimings();
}

int main() {
    while (true) {
        cout << "\nSTUDENT DAY PLANNER\n";
        cout << "1. Load sample day\n";
        cout << "2. Enter my activities\n";
        cout << "3. Exit\n";

        int choice = readNumber("Choose: ", 1, 3);
        if (choice == -1 || choice == 3) {
            return 0;
        }

        int n;
        if (choice == 1) {
            n = loadSampleDay();
        } else {
            n = enterActivities();
        }

        if (n == 0 || !resolveRequiredConflicts(n)) {
            return 0;
        }

        prepareActivities(n);
        showActivities(n);
        highestImportanceBacktracking();

        int bestScore = highestImportanceDP(false);
        int mostActivities = greedyCount();
        int chosen = choosePlan(n, bestScore, mostActivities);

        if (chosen == -1) {
            return 0;
        }

        showFinalSchedule(chosen, n);

        int compare = readNumber(
            "\nCompare the algorithms on this day? (1 = Yes, 2 = No): ", 1, 2);

        if (compare == -1) {
            return 0;
        }

        if (compare == 1) {
            compareCurrentDay(n, chosen);
        }

        waitForMenu();
    }
}
