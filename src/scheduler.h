#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Store task information
struct Task {
    string name;
    int priority;
    int burstTime;
    int waitingTime = 0;
    int turnaroundTime = 0;
};

class Scheduler {
private:
    vector<Task> tasks;

public:
    bool loadTasks(const string& filename);
    void runSJF();
    void runPriority();
    void printResults(const string& algorithm);
};

#endif