#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include "scheduler.h"

using namespace std;

// Read tasks from the input file
bool Scheduler::loadTasks(const string& filename) {
    ifstream inputFile(filename);

    if (!inputFile.is_open()) {
        cout << "Error: Cannot open " << filename << endl;
        return false;
    }

    string line;

    while (getline(inputFile, line)) {
        // Replace commas with spaces
        replace(line.begin(), line.end(), ',', ' ');

        stringstream ss(line);
        Task task;

        if (ss >> task.name >> task.priority >> task.burstTime) {
            tasks.push_back(task);
        }
    }

    inputFile.close();

    cout << "Loaded " << tasks.size()
         << " tasks successfully." << endl;

    return !tasks.empty();
}

// Execute Shortest-Job-First scheduling
void Scheduler::runSJF() {
    // Sort tasks by CPU burst time
    stable_sort(tasks.begin(), tasks.end(),
        [](const Task& a, const Task& b) {
            return a.burstTime < b.burstTime;
        });

    int clock = 0;

    for (Task& task : tasks) {
        task.waitingTime = clock;

        clock += task.burstTime;

        task.turnaroundTime = clock;
    }
}

// Execute non-preemptive Priority Scheduling
void Scheduler::runPriority() {
    // Sort tasks from highest to lowest priority
    stable_sort(tasks.begin(), tasks.end(),
        [](const Task& a, const Task& b) {
            return a.priority > b.priority;
        });

    int clock = 0;

    for (Task& task : tasks) {
        task.waitingTime = clock;

        clock += task.burstTime;

        task.turnaroundTime = clock;
    }
}
// Display scheduling results
void Scheduler::printResults(const string& algorithm) {
    if (tasks.empty()) {
        cout << "No tasks available." << endl;
        return;
    }

    double totalWaiting = 0;
    double totalTurnaround = 0;
    int simulationTime = 0;

    cout << "\n===== " << algorithm
         << " Simulation Results =====" << endl;

    cout << left
         << setw(10) << "Task"
         << setw(12) << "Priority"
         << setw(12) << "Burst"
         << setw(12) << "Waiting"
         << setw(15) << "Turnaround" << endl;

    for (const Task& task : tasks) {
        cout << left
             << setw(10) << task.name
             << setw(12) << task.priority
             << setw(12) << task.burstTime
             << setw(12) << task.waitingTime
             << setw(15) << task.turnaroundTime << endl;

        totalWaiting += task.waitingTime;
        totalTurnaround += task.turnaroundTime;
        simulationTime += task.burstTime;
    }

    cout << fixed << setprecision(3);

    cout << "\nNumber of tasks: "
         << tasks.size() << endl;

    cout << "Total simulation length: "
         << simulationTime << " ms" << endl;

    cout << "Average turnaround time: "
         << totalTurnaround / tasks.size()
         << " ms" << endl;

    cout << "Average waiting time: "
         << totalWaiting / tasks.size()
         << " ms" << endl;

    cout << "==========================================" << endl;
}
