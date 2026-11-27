#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include <string>
#include "simulation.h"

using namespace std;

// Initialize simulation variables
Simulation::Simulation(long long q, long long cs) {
    clock = 0;
    quantum = q;
    contextSwitch = cs;

    runningProcess = -1;
    completedProcesses = 0;
    maxQueueLength = 0;
    queueArea = 0;
}

// Add a new event to the event list
void Simulation::scheduleEvent(Event event) {
    eventList.push(event);
}


// Read process information from the input file
bool Simulation::loadProcesses(const string& filename) {
    ifstream inputFile(filename);

    if (!inputFile.is_open()) {
        cout << "Error: Cannot open " << filename << endl;
        return false;
    }

    double arrival;
    double burst;
    int id = 0;

    while (inputFile >> arrival >> burst) {
        Process p;

        p.id = id;
        p.arrivalTime = llround(arrival * 1000);
        p.burstTime = llround(burst * 1000);
        p.remainingTime = p.burstTime;

        processes.push_back(p);

        // Schedule the process arrival event
        Event event;
        event.time = p.arrivalTime;
        event.type = EventType::ARRIVAL;
        event.processId = p.id;

        scheduleEvent(event);

        id++;
    }

    inputFile.close();

    cout << "Loaded " << processes.size()
         << " processes successfully." << endl;

    return !processes.empty();
}

//Implement the simulation clock
// Run the event-driven simulation
void Simulation::run() {
    while (!eventList.empty()) {
        Event event = eventList.top();
        eventList.pop();

        // Calculate accumulated ready queue length
        queueArea += static_cast<long long>(readyQueue.size())
                     * (event.time - clock);

        // Advance the simulation clock
        clock = event.time;

        // Handle the current event
        switch (event.type) {
            case EventType::ARRIVAL:
                handleArrival(event);
                break;

            case EventType::DISPATCH_COMPLETE:
                handleDispatchComplete(event);
                break;

            case EventType::TIME_SLICE_END:
                handleTimeSliceEnd(event);
                break;

            case EventType::PROCESS_COMPLETE:
                handleProcessComplete(event);
                break;
        }

        if (completedProcesses == static_cast<int>(processes.size())) {
    break;
}
    }
}

// Handle a new process arrival
void Simulation::handleArrival(Event event) {
    // Add the process to the ready queue
    readyQueue.push(event.processId);

    // Update the maximum ready queue length
    maxQueueLength = max(
        maxQueueLength,
        static_cast<int>(readyQueue.size())
    );

    // Dispatch a process if the CPU is idle
    if (runningProcess == -1) {
        dispatch();
    }
}

// Select the next process from the ready queue
void Simulation::dispatch() {
    if (readyQueue.empty() || runningProcess != -1) {
        return;
    }

    // Select the first process in the ready queue
    runningProcess = readyQueue.front();
    readyQueue.pop();

    // Schedule the end of dispatcher overhead
    Event event;
    event.time = clock + contextSwitch;
    event.type = EventType::DISPATCH_COMPLETE;
    event.processId = runningProcess;

    scheduleEvent(event);
}

//Implement Round Robin event handlers
// Start executing the selected process
void Simulation::handleDispatchComplete(Event event) {
    Process& p = processes[event.processId];

    // Record the first execution time
    if (p.startTime == -1) {
        p.startTime = clock;
    }

    // Determine how long the process can execute
    long long executionTime = min(quantum, p.remainingTime);

    Event nextEvent;
    nextEvent.time = clock + executionTime;
    nextEvent.processId = p.id;

    if (p.remainingTime <= quantum) {
        nextEvent.type = EventType::PROCESS_COMPLETE;
    } else {
        nextEvent.type = EventType::TIME_SLICE_END;
    }

    scheduleEvent(nextEvent);
}

// Handle an expired time quantum
void Simulation::handleTimeSliceEnd(Event event) {
    Process& p = processes[event.processId];

    // Reduce the remaining CPU time
    p.remainingTime -= quantum;

    // Return the unfinished process to the ready queue
    readyQueue.push(p.id);

    // Update maximum ready queue length
    maxQueueLength = max(
        maxQueueLength,
        static_cast<int>(readyQueue.size())
    );

    // Release the CPU
    runningProcess = -1;

    // Dispatch the next process
    dispatch();
}

// Handle a completed process
void Simulation::handleProcessComplete(Event event) {
    Process& p = processes[event.processId];

    p.remainingTime = 0;
    p.completionTime = clock;

    // Calculate turnaround time
    p.turnaroundTime = p.completionTime - p.arrivalTime;

    // Calculate total waiting time
    p.waitingTime = p.turnaroundTime - p.burstTime;

    // Update the number of completed processes
    completedProcesses++;

    // Release the CPU
    runningProcess = -1;

    // Dispatch the next process
    dispatch();
}
git add src/simulation.cpp
