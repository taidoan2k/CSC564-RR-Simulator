#include <iostream>
#include "simulation.h"

using namespace std;

int main() {
    long long quantum;
    long long contextSwitch;

    cout << "===== Round Robin Scheduling Simulator =====" << endl;

    // Get time quantum from the user
    cout << "Enter time quantum (ms): ";

    if (!(cin >> quantum) || quantum <= 0) {
        cout << "Error: Invalid time quantum." << endl;
        return 1;
    }

    // Get dispatcher overhead from the user
    cout << "Enter context switch time (ms): ";

    if (!(cin >> contextSwitch) || contextSwitch < 0) {
        cout << "Error: Invalid context switch time." << endl;
        return 1;
    }

    // Create the simulation object
    Simulation simulator(quantum, contextSwitch);

    // Load the input dataset
    if (!simulator.loadProcesses("data/processes.txt")) {
        return 1;
    }

    // Run the simulation
    simulator.run();

    // Display performance results
    simulator.printResults();

    return 0;
}
