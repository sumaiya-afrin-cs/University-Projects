# CPU Scheduling Algorithm Simulator and Evaluator

This project is a C++-based console application that simulates and evaluates four CPU scheduling algorithms used in **Operating Systems**.

The application allows users to enter process information, simulate different scheduling algorithms, visualize execution sequences through Gantt charts, and compare algorithm performance based on average waiting time.

---

## Application Features

### Process Management

- Allows users to enter and update process information
- Supports up to 100 processes
- Automatically assigns process identifiers
- Validates user input before processing

### CPU Scheduling Simulation

- Simulates four CPU scheduling algorithms
- Supports both preemptive and non-preemptive scheduling
- Allows users to specify a time quantum for applicable algorithms
- Handles process arrival times and CPU idle periods

### Gantt Chart Visualization

- Displays the execution sequence of processes
- Shows the start and end times of execution intervals
- Represents CPU idle periods
- Displays scheduling timelines in milliseconds

### Performance Evaluation

- Calculates waiting time for each process
- Calculates turnaround time for each process
- Calculates average waiting time
- Calculates average turnaround time
- Displays process information and results in a structured table

### Algorithm Comparison

- Compares all four scheduling algorithms using the same process information
- Displays the average waiting time of each algorithm
- Identifies the algorithm or algorithms with the lowest average waiting time for the given input

---

## Scheduling Algorithms Implemented

### First-Come, First-Served (FCFS)

- Executes processes in order of arrival
- Uses a non-preemptive scheduling approach
- Allows each process to complete before executing the next process

### Preemptive Shortest Job First (SJF)

- Also known as Shortest Remaining Time First (SRTF)
- Selects the available process with the shortest remaining burst time
- Preempts the running process when a process with a shorter remaining time becomes available

### Round Robin (RR)

- Assigns a fixed time quantum to each process
- Uses a FIFO ready queue to manage processes
- Returns unfinished processes to the ready queue after their time quantum expires

### Priority Scheduling

- Executes processes according to their assigned priority
- A smaller priority number represents a higher priority
- Supports preemption when a higher-priority process becomes available
- Uses time quantum-based rotation among processes with equal priority

---

## Process Information Stored

Each process includes:

- Process ID
- Arrival time
- Burst time
- Priority

The application calculates the following performance metrics:

- Waiting time
- Turnaround time
- Average waiting time
- Average turnaround time

---

## Implementation Details

- Each scheduling algorithm is implemented in a separate source file
- Process information and execution blocks are represented using structures
- Vectors are used to store processes and scheduling results
- Queues and deques are used to manage ready processes
- CPU execution is represented using scheduling blocks
- Scheduling algorithms account for process arrival times and CPU idle periods
- A shared header file contains common structures and function declarations
- Data is stored in memory during runtime
- The project follows a modular programming approach

---

## User Interface

- Built using a console-based interface
- Uses a menu-driven navigation system
- Supports features such as:
  - Process input and update
  - Individual algorithm simulation
  - Time quantum configuration
  - Gantt chart visualization
  - Performance metrics display
  - Scheduling algorithm comparison
  - Input validation

---

## Technologies Used

- Programming Language: C++ (C++11)
- User Interface: Command-Line Interface (CLI)
- Data Structures: Structures, Vectors, Queues, and Deques
- Core Concept: Operating System CPU Scheduling
- Programming Approach: Modular Programming
- IDE: Code::Blocks
- Compiler: GCC

---

## Project Structure

```
CPU_Scheduling/
│
├── main.cpp
├── fcfs.cpp
├── sjf.cpp
├── round_robin.cpp
├── priority.cpp
├── scheduling.h
├── CPU_Scheduling.cbp
└── README.md
```

