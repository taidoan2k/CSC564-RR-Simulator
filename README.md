# CSC564 - CPU Scheduling Simulator

## Project Overview

This project simulates CPU scheduling algorithms using C++.
The main objective is to analyze the performance of Round
Robin scheduling under different time quantums and context
switch overheads.

## Scheduling Algorithms

1. First-Come, First-Served (FCFS)
2. Round Robin (RR)
3. Shortest Job First (SJF)
4. Priority Scheduling

## Requirements

- C++17 or later
- GCC or Clang compiler
- Terminal or command prompt
- Git (for cloning the repository)

No external libraries or Python are required.

## Project Structure

    CSC564-RR-Simulator/
    ├── src/
    │   ├── main.cpp
    │   ├── process.h
    │   ├── event.h
    │   ├── simulation.h
    │   ├── simulation.cpp
    │   ├── scheduler.h
    │   └── scheduler.cpp
    ├── data/
    │   ├── processes.txt
    │   └── tasks.txt
    ├── results/
    │   ├── rr_results.csv
    │   └── other_algorithms.txt
    ├── tests/
    ├── .gitignore
    └── README.md

## Compilation

Run the following commands from the project root directory.

### macOS

    clang++ -std=c++17 -Wall -Wextra src/main.cpp src/simulation.cpp src/scheduler.cpp -o simulator

### Linux

    g++ -std=c++17 -Wall -Wextra src/main.cpp src/simulation.cpp src/scheduler.cpp -o simulator

## Running the Program

    ./simulator

The program displays the following menu:

    1. First-Come, First-Served (FCFS)
    2. Round Robin (RR)
    3. Shortest Job First (SJF)
    4. Priority Scheduling
    5. Run All 24 RR Experiments

Select the desired scheduling algorithm.

For Round Robin, enter the time quantum and context switch
time in milliseconds.

Select option 5 to automatically run all 24 RR experiments
and export the results to results/rr_results.csv.

## Round Robin Experiments

Time quantums:

- 50 ms
- 100 ms
- 250 ms
- 500 ms

Context switch overheads:

- 0 ms
- 5 ms
- 10 ms
- 15 ms
- 20 ms
- 25 ms

The program runs every combination, producing a total of
24 experiments.

## Performance Metrics

- Total simulation length
- Average turnaround time
- Average waiting time
- Average ready queue length
- Maximum ready queue length

SJF and Priority Scheduling report the first three metrics.

## Program Structure

- main.cpp: Handles user input, menu selection, and
  automated experiments.
- process.h: Defines process information and statistics.
- event.h: Defines simulation events.
- simulation.h and simulation.cpp: Implement the
  event-driven FCFS and Round Robin simulator.
- scheduler.h and scheduler.cpp: Implement SJF and
  Priority Scheduling.

## Simulation Assumptions

- The simulator uses a single CPU.
- Processes require CPU execution without I/O blocking.
- Round Robin uses a FIFO ready queue.
- Context switch overhead is applied on every RR dispatch.
- FCFS, SJF, and Priority use zero dispatcher overhead.
- SJF and Priority tasks arrive at the same time.
- Higher priority numbers indicate higher priority.
- Waiting time equals turnaround time minus CPU burst time.
- FCFS and RR time results are displayed in seconds.
- SJF and Priority time results are displayed in milliseconds.

## Results

The results directory contains:

- rr_results.csv: Results of all 24 Round Robin experiments.
- other_algorithms.txt: Results of FCFS, SJF, and Priority.

The CSV file can be opened in Microsoft Excel for
performance analysis and chart creation.

