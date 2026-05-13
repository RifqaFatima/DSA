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

void SJFPreemptive(Process p[], int n) {
    int completed = 0, currentTime = 0;
    int prev = -1;

    int ganttProc[100];
    int ganttTime[100];
    int g = 0;

    // initialize remaining time
    for(int i = 0; i < n; i++) {
        p[i].remaining = p[i].burst;
        p[i].wait = 0;
    }

    while(completed < n) {
        int idx = -1;
        int minRem = 1e9;

        // select process with shortest remaining time
        for(int i = 0; i < n; i++) {
            if(p[i].arrival <= currentTime && p[i].remaining > 0 &&
               p[i].remaining < minRem) {
                minRem = p[i].remaining;
                idx = i;
            }
        }

        if(idx == -1) {
            currentTime++;
            continue;
        }

        // store Gantt chart only on process change
        if(prev != idx) {
            ganttProc[g] = idx;
            ganttTime[g] = currentTime;
            g++;
            prev = idx;
        }

        // execute for 1 unit
        p[idx].remaining--;
        currentTime++;

        // process completed
        if(p[idx].remaining == 0) {
            completed++;
            int finish = currentTime;
            p[idx].turnaround = finish - p[idx].arrival;
            p[idx].wait = p[idx].turnaround - p[idx].burst;
        }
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
    float avgW = 0, avgT = 0;
    cout << "\n\nProcess\tArrival\tBurst\tWaiting\tTurnaround\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << p[i].pid << "\t"
             << p[i].arrival << "\t"
             << p[i].burst << "\t"
             << p[i].wait << "\t"
             << p[i].turnaround << "\n";

        avgW += p[i].wait;
        avgT += p[i].turnaround;
    }

    cout << "\nAverage Waiting Time = " << avgW / n;
    cout << "\nAverage Turnaround Time = " << avgT / n << "\n";
}


