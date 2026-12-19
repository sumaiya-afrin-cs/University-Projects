# Student Day Planner

This project is a C++-based console application that helps students organize their daily activities using **Activity Selection, Dynamic Programming, Backtracking, Merge Sort, and Binary Search** algorithms.

The application allows users to schedule required and optional activities, resolve scheduling conflicts, generate valid daily plans, and select a suitable schedule based on activity count and importance.

---

## Application Features

### Activity Input

- Allows users to enter up to 10 daily activities
- Supports both required and optional activities
- Assigns importance scores from 1 to 5 to optional activities
- Provides a predefined sample day for demonstration

### Conflict Detection and Resolution

- Detects overlapping activities based on their start and finish times
- Allows users to resolve conflicts between required activities
- Supports rescheduling or converting required activities into optional activities
- Excludes optional activities that conflict with required activities

### Generate Daily Plans

- Generates all valid combinations of non-overlapping optional activities
- Ensures that every plan includes all required activities
- Displays the activity count and total importance score of each plan
- Identifies plans with the highest importance and maximum number of activities

### Select and View Schedule

- Allows users to select their preferred daily plan
- Displays the final schedule in chronological order
- Shows the total number of selected optional activities and their importance score
- Displays excluded activities and explains scheduling conflicts

### Algorithm Performance Comparison

- Compares Backtracking and Dynamic Programming on the same scheduling problem
- Displays the highest importance score calculated by both algorithms
- Shows step-by-step Dynamic Programming calculations
- Measures average execution time over 500 runs in microseconds

---

## Activity Information Stored

Each activity includes:

- Activity name
- Start time
- Finish time
- Activity type (Required or Optional)
- Importance score

---

## Algorithms Used

### Merge Sort

- Sorts activities based on their finish times
- Prepares activities for subsequent scheduling algorithms
- Time Complexity: O(n log n)

### Greedy Activity Selection

- Selects compatible optional activities based on their earliest finish times
- Determines the maximum number of non-overlapping optional activities
- Time Complexity: O(n), after sorting

### Binary Search

- Finds the latest compatible preceding activity
- Improves the efficiency of the Dynamic Programming approach
- Time Complexity: O(log n) per search

### Dynamic Programming

- Solves the Weighted Interval Scheduling problem
- Calculates the maximum achievable importance score
- Compares the outcomes of selecting and skipping each optional activity
- Time Complexity: O(n log n), including Binary Search

### Backtracking

- Explores possible combinations of eligible optional activities
- Generates all valid non-overlapping activity plans
- Determines the maximum achievable importance score
- Time Complexity: O(n × 2ⁿ) in the worst case, including plan storage

---

## Implementation Details

- Activities and generated plans are stored using structures and arrays
- Time is converted into minutes for scheduling and conflict detection
- Required activities are prioritized over optional activities
- Optional activities are evaluated based on compatibility and importance
- All five algorithms are implemented manually
- Supports a maximum of 10 activities and 1,024 possible plans
- Data is stored in memory during runtime
- Execution time is measured using the C++ Chrono library

---

## User Interface

- Built using a console-based interface
- Uses a menu-driven navigation system
- Supports features such as:
  - Custom activity input
  - Predefined sample day
  - Input validation
  - Conflict resolution
  - Paginated plan selection
  - Final schedule display
  - Algorithm performance comparison

---

## Technologies Used

- Programming Language: C++
- User Interface: Command-Line Interface (CLI)
- Data Structures: Arrays and Structures
- Algorithmic Techniques: Greedy, Dynamic Programming, Backtracking, Divide and Conquer, and Binary Search
- Standard Library: C++ Standard Library
- Performance Measurement: Chrono Library

---

## Project Structure

```
CSE246-Mini-Project/
│
├── CSE246(Algorithms).cpp
└── README.md
```
