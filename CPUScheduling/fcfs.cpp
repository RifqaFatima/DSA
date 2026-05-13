#include <iostream>
using namespace std;

struct Process {
    int pid;
    int arrival;
    int burst;
    int wait;
    int turnaround;
};

// FCFS Scheduling function
void FCFS(Process p[], int n) {
    int currentTime = 0;
    float totalWait = 0, totalTurnaround = 0;

    // Compute waiting and turnaround times
    for(int i = 0; i < n; i++) {
        if(currentTime < p[i].arrival) {
            currentTime = p[i].arrival; // CPU idle till process arrives
        }
        p[i].wait = currentTime - p[i].arrival;
        p[i].turnaround = p[i].wait + p[i].burst;
        currentTime += p[i].burst;

        totalWait += p[i].wait;
        totalTurnaround += p[i].turnaround;
    }

    // Print Gantt chart
    cout << "\nGantt Chart:\n";
    for(int i = 0; i < n; i++) {
        cout << "|  P" << p[i].pid << "  ";
    }
    cout << "|\n";

    int time = 0;
    cout << "0";
    for(int i = 0; i < n; i++) {
        if(time < p[i].arrival) time = p[i].arrival;
        time += p[i].burst;
        cout << "     " << time;
    }

    // Print process info
    cout << "\n\nProcess\tArrival\tBurst\tWaiting\tTurnaround\n";
    for(int i = 0; i < n; i++) {
        cout << "P" << p[i].pid << "\t" << p[i].arrival << "\t" << p[i].burst
             << "\t" << p[i].wait << "\t" << p[i].turnaround << "\n";
    }

    cout << "\nAverage Waiting Time: " << totalWait/n;
    cout << "\nAverage Turnaround Time: " << totalTurnaround/n << "\n";
}

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    Process p[n];

    for(int i = 0; i < n; i++) {
        p[i].pid = i+1;
        cout << "Enter arrival time and burst time for P" << i+1 << ": ";
        cin >> p[i].arrival >> p[i].burst;
    }

    FCFS(p, n); // Call the FCFS function

    return 0;
}
