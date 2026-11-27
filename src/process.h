#ifndef PROCESS_H
#define PROCESS_H

struct Process {
    int id;
    long long arrivalTime;
    long long burstTime;
    long long remainingTime;
    long long startTime = -1;
    long long completionTime = 0;
    long long waitingTime = 0;
    long long turnaroundTime = 0;
};

#endif