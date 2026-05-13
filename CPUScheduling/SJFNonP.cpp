#include <iostream>
using namespace std;

struct Process {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int wait;
    int turnaround;
    bool done = false;
};

void SJFPreemptive(Process p[], int n) {
    int completed = 0, currentTime = 0;
    float totalWait = 0, totalTurnaround = 0;

    cout << "\nGantt Chart:\n";

    int lastPid = -1;

    while (completed < n) {
        int idx = -1;
        int minRemaining = 1e9;

        // Select process with shortest remaining time
        for (int i = 0; i < n; i++) {
            if (!p[i].done && p[i].arrival <= currentTime && p[i].remaining < minRemaining) {
                minRemaining = p[i].remaining;
                idx = i;
            }
        }

        // If no process available, CPU idle
        if (idx == -1) {
            currentTime++;
            continue;
        }

        // Print Gantt only when process changes
        if (lastPid != p[idx].pid) {
            cout << "| P" << p[idx].pid << " ";
            lastPid = p[idx].pid;
        }

        // Execute for 1 unit
        p[idx].remaining--;
        currentTime++;

        // If process finishes
        if (p[idx].remaining == 0) {
            p[idx].done = true;
            completed++;

            p[idx].turnaround = currentTime - p[idx].arrival;
            p[idx].wait = p[idx].turnaround - p[idx].burst;

            totalWait += p[idx].wait;
            totalTurnaround += p[idx].turnaround;
        }
    }

    cout << "|\n";

    // Print process table
    cout << "\nProcess\tArrival\tBurst\tWaiting\tTurnaround\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << p[i].pid << "\t"
             << p[i].arrival << "\t"
             << p[i].burst << "\t"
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
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;   // P1, P2, ...
        cout << "Enter arrival time and burst time for P" << i + 1 << ": ";
        cin >> p[i].arrival >> p[i].burst;
        p[i].remaining = p[i].burst;
    }

    SJFPreemptive(p, n);

    return 0;
}
