#include <iostream>
using namespace std;

struct Process {
    int pid;
    int arrival;
    int burst;
    int priority;
    int wait;
    int turnaround;
    bool done = false;
};

void PriorityNonPreemptive(Process p[], int n) {
    int completed = 0, currentTime = 0;
    float totalWait = 0, totalTurnaround = 0;

    int ganttOrder[n];
    int ganttTime[n];
    int idxGantt = 0;

    cout << "\nGantt Chart:\n";

    while(completed < n) {
        int idx = -1;
        int bestPriority = 1e9;

        // Select highest priority process that has arrived
        for(int i = 0; i < n; i++) {
            if(!p[i].done && p[i].arrival <= currentTime) {
                if(p[i].priority < bestPriority) {
                    bestPriority = p[i].priority;
                    idx = i;
                }
            }
        }

        // CPU idle
        if(idx == -1) {
            currentTime++;
            continue;
        }

        // Execute selected process
        p[idx].wait = currentTime - p[idx].arrival;
        p[idx].turnaround = p[idx].wait + p[idx].burst;

        currentTime += p[idx].burst;
        p[idx].done = true;

        ganttOrder[idxGantt] = idx;
        ganttTime[idxGantt] = currentTime;
        idxGantt++;

        totalWait += p[idx].wait;
        totalTurnaround += p[idx].turnaround;
        completed++;
    }

    // Print Gantt chart
    for(int i = 0; i < n; i++) {
        cout << "| P" << p[ganttOrder[i]].pid << " ";
    }
    cout << "|\n";

    cout << "0";
    for(int i = 0; i < n; i++) {
        cout << "    " << ganttTime[i];
    }

    // Process table
    cout << "\n\nProcess\tArrival\tBurst\tPriority\tWaiting\tTurnaround\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << p[i].pid << "\t"
             << p[i].arrival << "\t"
             << p[i].burst << "\t"
             << p[i].priority << "\t\t"
             << p[i].wait << "\t"
             << p[i].turnaround << "\n";
    }

    cout << "\nAverage Waiting Time: " << totalWait / n;
    cout << "\nAverage Turnaround Time: " << totalTurnaround / n << "\n";
}

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    Process p[n];
    for(int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        cout << "Enter arrival, burst and priority for P" << i+1 << ": ";
        cin >> p[i].arrival >> p[i].burst >> p[i].priority;
    }

    PriorityNonPreemptive(p, n);
    return 0;
}
