#include <iostream>
#include "simulation.h"
#include "scheduler.h"

using namespace std;

int main() {
    int choice;

    cout << "===== CPU Scheduling Simulator =====" << endl;
    cout << "1. First-Come, First-Served (FCFS)" << endl;
    cout << "2. Round Robin (RR)" << endl;
    cout << "3. Shortest Job First (SJF)" << endl;
    cout << "4. Priority Scheduling" << endl;
    cout << "Select scheduling algorithm: ";

    // Validate user selection
    if (!(cin >> choice) || choice < 1 || choice > 4) {
        cout << "Error: Invalid selection." << endl;
        return 1;
    }

    // FCFS and Round Robin
    if (choice == 1 || choice == 2) {
        long long quantum = 0;
        long long contextSwitch = 0;

        bool isFCFS = (choice == 1);

        // Round Robin requires additional parameters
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

        Simulation simulator(quantum, contextSwitch, isFCFS);

        if (!simulator.loadProcesses("data/processes.txt")) {
            return 1;
        }

        simulator.run();
        simulator.printResults();
    }

    // SJF and Priority Scheduling
    else {
        Scheduler scheduler;

        if (!scheduler.loadTasks("data/tasks.txt")) {
            return 1;
        }

        if (choice == 3) {
            scheduler.runSJF();
            scheduler.printResults("SJF");
        } else {
            scheduler.runPriority();
            scheduler.printResults("Priority");
        }
    }

    return 0;
}