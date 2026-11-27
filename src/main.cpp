#include <iostream>
#include <fstream>
#include <filesystem>
#include "simulation.h"
#include "scheduler.h"


using namespace std;

// Automatically run all 24 RR experiments
bool runAllExperiments() {
    int quantums[] = {50, 100, 250, 500};
    int contextSwitches[] = {0, 5, 10, 15, 20, 25};

    // Create results directory
    filesystem::create_directories("results");

    // Create CSV output file
    ofstream outputFile("results/rr_results.csv");

    if (!outputFile.is_open()) {
        cout << "Error: Cannot create results file." << endl;
        return false;
    }

    // Write CSV column headers
    outputFile << "Time Quantum (ms),"
               << "Context Switch (ms),"
               << "Simulation Length (s),"
               << "Average Turnaround Time (s),"
               << "Average Waiting Time (s),"
               << "Average Ready Queue Length,"
               << "Maximum Ready Queue Length"
               << endl;

    int count = 0;

    // Run every combination
    for (int quantum : quantums) {
        for (int contextSwitch : contextSwitches) {

            Simulation simulator(quantum, contextSwitch, false);

            if (!simulator.loadProcesses("data/processes.txt")) {
                return false;
            }

            simulator.run();
            simulator.printResults();
            simulator.saveResults(outputFile);

            count++;

            cout << "[" << count << "/24] Completed: "
                 << "Quantum = " << quantum << " ms, "
                 << "Context Switch = " << contextSwitch
                 << " ms" << endl;
        }
    }

    outputFile.close();

    if (!outputFile) {
        cout << "Error: Failed to save results." << endl;
        return false;
    }

    cout << "\nAll 24 experiments completed successfully." << endl;
    cout << "Results saved to results/rr_results.csv" << endl;

    return true;
}

int main() {
    int choice;

    cout << "===== CPU Scheduling Simulator =====" << endl;
    cout << "1. First-Come, First-Served (FCFS)" << endl;
    cout << "2. Round Robin (RR)" << endl;
    cout << "3. Shortest Job First (SJF)" << endl;
    cout << "4. Priority Scheduling" << endl;
    cout << "5. Run All 24 RR Experiments" << endl;
    cout << "Select scheduling algorithm: ";

    // Validate user selection
    if (!(cin >> choice) || choice < 1 || choice > 5) {
        cout << "Error: Invalid selection." << endl;
        return 1;
    }
    // Run all automated RR experiments
    if (choice == 5) {
    return runAllExperiments() ? 0 : 1;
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