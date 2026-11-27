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
