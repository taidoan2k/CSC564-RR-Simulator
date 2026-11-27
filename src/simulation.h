#ifndef SIMULATION_H
#define SIMULATION_H

#include <iostream>
#include <fstream>
#include <queue>
#include <vector>
#include "process.h"
#include "event.h"

using namespace std;

// Compare events by their scheduled time
struct CompareEvent {
    bool operator()(const Event& a, const Event& b) const {
        if (a.time == b.time)
            return static_cast<int>(a.type) > static_cast<int>(b.type);

        return a.time > b.time;
    }
};

class Simulation {
private:
    vector<Process> processes;
    queue<int> readyQueue;

    priority_queue<Event, vector<Event>, CompareEvent> eventList;

    long long clock;
    long long quantum;
    long long contextSwitch;
    bool isFCFS;

    int runningProcess;
    int completedProcesses;
    int maxQueueLength;

    long long queueArea;

public:
    Simulation(long long q, long long cs, bool fcfs = false);

    bool loadProcesses(const string& filename);
    void run();
    void printResults();
    void saveResults(ostream& output);

private:
    void scheduleEvent(Event event);
    void handleArrival(Event event);
    void dispatch();
    void handleDispatchComplete(Event event);
    void handleTimeSliceEnd(Event event);
    void handleProcessComplete(Event event);
};

#endif