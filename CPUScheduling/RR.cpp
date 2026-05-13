#include <iostream>
using namespace std;

struct Process {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int wait;
    int turnaround;
};

void RoundRobin(Process p[], int n, int timeQuantum) {
    int currentTime = 0, completed = 0;
    float totalWait = 0, totalTurnaround = 0;

    int ganttProc[1000];  // store execution order
    int ganttTime[1000];  // store time markers
    int g = 0;

    // initialize remaining time
    for(int i = 0; i < n; i++) {
        p[i].remaining = p[i].burst;
        p[i].wait = 0;
    }

    while(completed < n) {
        bool executed = false;

        for(int i = 0; i < n; i++) {
            if(p[i].arrival <= currentTime && p[i].remaining > 0) {
                int execTime = (p[i].remaining < timeQuantum) ? p[i].remaining : timeQuantum;

                // store Gantt chart
                ganttProc[g] = i;
                ganttTime[g] = currentTime;
                g++;

                currentTime += execTime;
                p[i].remaining -= execTime;

                if(p[i].remaining == 0) {
                    completed++;
                    p[i].turnaround = currentTime - p[i].arrival;
                    p[i].wait = p[i].turnaround - p[i].burst;
                    totalWait += p[i].wait;
                    totalTurnaround += p[i].turnaround;
                }

                executed = true;
            }
        }

        // CPU idle
        if(!executed) currentTime++;
    }

    // last time marker
    ganttTime[g] = currentTime;

    // ---- GANTT CHART ----
    cout << "\nGantt Chart:\n";
    for(int i = 0; i < g; i++) {
        cout << "| P" << p[ganttProc[i]].pid << " ";
    }
    cout << "|\n";

    // time line
    for(int i = 0; i <= g; i++) {
        cout << ganttTime[i] << "   ";
    }

    // ---- TABLE ----
    cout << "\n\nProcess\tArrival\tBurst\tWaiting\tTurnaround\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << p[i].pid << "\t"
             << p[i].arrival << "\t"
             << p[i].burst << "\t"
             << p[i].wait << "\t"
             << p[i].turnaround << "\n";
    }

    cout << "\nAverage Waiting Time = " << totalWait / n;
    cout << "\nAverage Turnaround Time = " << totalTurnaround / n << "\n";
}

int main() {
    int n, tq;
    cout << "Enter number of processes: ";
    cin >> n;

    Process p[n];
    for(int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        cout << "Enter arrival and burst for P" << i+1 << ": ";
        cin >> p[i].arrival >> p[i].burst;
    }

    cout << "Enter Time Quantum: ";
    cin >> tq;

    RoundRobin(p, n, tq);
    return 0;
}
