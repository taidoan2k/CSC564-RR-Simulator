#include <iostream>
#include "simulation.h"

using namespace std;

int main() {
    int choice;
    long long quantum = 0;
    long long contextSwitch = 0;

    cout << "===== CPU Scheduling Simulator =====" << endl;
    cout << "1. First-Come, First-Served (FCFS)" << endl;
    cout << "2. Round Robin (RR)" << endl;
    cout << "Select scheduling algorithm: ";

    if (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cout << "Error: Invalid selection." << endl;
        return 1;
    }

    bool isFCFS = (choice == 1);

    // Round Robin requires a time quantum
    if (!isFCFS) {
        cout << "Enter time quantum (ms): ";

        if (!(cin >> quantum) || quantum <= 0) {
            cout << "Error: Invalid time quantum." << endl;
            return 1;
        }

        cout << "Enter context switch time (ms): ";

        if (!(cin >> contextSwitch) || contextSwitch < 0) {
            cout << "Error: Invalid context switch time." << endl;
            return 1;
        }
    }

    // Create the selected simulator
    Simulation simulator(quantum, contextSwitch, isFCFS);

    // Load the input dataset
    if (!simulator.loadProcesses("data/processes.txt")) {
        return 1;
    }

    simulator.run();
    simulator.printResults();

    return 0;
}