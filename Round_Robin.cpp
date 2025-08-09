#include <iostream>
#include <queue>
#include <vector>
#include <iomanip>

using namespace std;

// Process Class
class Process {
public:
    int pid;           // Process ID
    int arrivalTime;   // Arrival Time
    int burstTime;     // Burst Time
    int remainingTime; // Remaining Time
    int completionTime;
    int waitingTime;
    int turnaroundTime;

    Process(int id, int at, int bt) {
        pid = id;
        arrivalTime = at;
        burstTime = bt;
        remainingTime = bt;
        completionTime = waitingTime = turnaroundTime = 0;
    }
};

// Round Robin Scheduler Class
class RoundRobin {
private:
    vector<Process> processes;
    int timeQuantum;

public:
    RoundRobin(vector<Process> p, int tq) : processes(p), timeQuantum(tq) {}

    void schedule() {
        queue<int> q; // Queue to store indices of processes
        int time = 0, completed = 0;
        vector<bool> inQueue(processes.size(), false);

        // Sort by arrival time
        sort(processes.begin(), processes.end(),
            [](Process &a, Process &b) { return a.arrivalTime < b.arrivalTime; });

        // Push first arrived process
        q.push(0);
        inQueue[0] = true;

        while (!q.empty()) {
            int i = q.front();
            q.pop();

            // Execute process for time quantum or remaining time
            int execTime = min(timeQuantum, processes[i].remainingTime);
            time = max(time, processes[i].arrivalTime) + execTime;
            processes[i].remainingTime -= execTime;

            // If completed
            if (processes[i].remainingTime == 0) {
                processes[i].completionTime = time;
                processes[i].turnaroundTime = processes[i].completionTime - processes[i].arrivalTime;
                processes[i].waitingTime = processes[i].turnaroundTime - processes[i].burstTime;
                completed++;
            }

            // Push newly arrived processes
            for (int j = 0; j < processes.size(); j++) {
                if (!inQueue[j] && processes[j].arrivalTime <= time && processes[j].remainingTime > 0) {
                    q.push(j);
                    inQueue[j] = true;
                }
            }

            // If current process not finished, push it back
            if (processes[i].remainingTime > 0) {
                q.push(i);
            }

            // If queue is empty but not all processes completed, jump to next available process
            if (q.empty() && completed < processes.size()) {
                for (int j = 0; j < processes.size(); j++) {
                    if (processes[j].remainingTime > 0) {
                        q.push(j);
                        inQueue[j] = true;
                        break;
                    }
                }
            }
        }
    }

    void displayResults() {
        double totalWT = 0, totalTAT = 0;
        cout << left << setw(10) << "PID" 
             << setw(15) << "Arrival Time" 
             << setw(12) << "Burst Time" 
             << setw(18) << "Completion Time"
             << setw(15) << "Waiting Time" 
             << "Turnaround Time\n";

        for (auto &p : processes) {
            cout << left << setw(10) << p.pid
                 << setw(15) << p.arrivalTime
                 << setw(12) << p.burstTime
                 << setw(18) << p.completionTime
                 << setw(15) << p.waitingTime
                 << p.turnaroundTime << "\n";

            totalWT += p.waitingTime;
            totalTAT += p.turnaroundTime;
        }

        cout << "\nAverage Waiting Time: " << (totalWT / processes.size());
        cout << "\nAverage Turnaround Time: " << (totalTAT / processes.size());

        // Throughput = total processes / total time
        int maxCT = 0;
        for (auto &p : processes) {
            maxCT = max(maxCT, p.completionTime);
        }
        cout << "\nThroughput: " << (double)processes.size() / maxCT << " processes/unit time\n";
    }
};

int main() {
    int n, tq;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> processes;
    for (int i = 0; i < n; i++) {
        int at, bt;
        cout << "Enter Arrival Time and Burst Time for Process " << i+1 << ": ";
        cin >> at >> bt;
        processes.push_back(Process(i+1, at, bt));
    }

    cout << "Enter Time Quantum: ";
    cin >> tq;

    RoundRobin rr(processes, tq);
    rr.schedule();
    rr.displayResults();

    return 0;
}

