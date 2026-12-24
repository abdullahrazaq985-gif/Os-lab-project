#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <queue>  

using namespace std;

struct Process {
    int id;
    double arrival, burst, remaining;
    int priority;

    double completion = 0;
    double waiting = 0;
    double turnaround = 0;
    double response = -1;
};

// CPU speed and power
double speed[3] = {0.5, 1.0, 1.5};
double power[3] = {20, 40, 70};

double sleepPower = 2;
double quantum = 2;

// Store results
struct Result {
    string name;
    double waiting, turnaround, response, energy;
    int misses;
};

vector<Result> results;

// Select CPU speed
int selectSpeed(Process p, double time, bool green) {

    if (!green)
        return 1;

    if (time + p.remaining / speed[0] <= p.arrival + p.burst + 10)
        return 0;

    if (time + p.remaining / speed[1] <= p.arrival + p.burst + 10)
        return 1;

    return 2;
}

// Run scheduling algorithm
void schedule(vector<Process> input, int type, bool green) {

    int n = input.size();

    double time = 0;
    double energy = 0;

    int completed = 0;

    vector<bool> done(n, false);

    queue<int> ready;

    vector<bool> added(n, false);

    while (completed < n) {

        int selected = -1;

        // Find available processes
        for (int i = 0; i < n; i++) {

            if (!done[i] && input[i].arrival <= time) {

                if (type == 3) {

                    if (!added[i]) {
                        ready.push(i);
                        added[i] = true;
                    }

                } else if (selected == -1) {

                    selected = i;

                } else if (type == 1 &&
                           input[i].burst < input[selected].burst) {

                    selected = i;

                } else if (type == 2 &&
                           input[i].priority < input[selected].priority) {

                    selected = i;
                }
            }
        }

        // Round Robin
        if (type == 3) {

            if (ready.empty()) {

                double next = 1e9;

                for (int i = 0; i < n; i++)
                    if (!done[i])
                        next = min(next, input[i].arrival);

                energy += sleepPower * (next - time) / 1000;
                time = next;
                continue;
            }

            selected = ready.front();
            ready.pop();
        }

        // Idle CPU
        if (selected == -1) {

            double next = 1e9;

            for (int i = 0; i < n; i++)
                if (!done[i])
                    next = min(next, input[i].arrival);

            energy += sleepPower * (next - time) / 1000;
            time = next;

            continue;
        }

        Process &p = input[selected];

        if (p.response == -1)
            p.response = time - p.arrival;

        int level = selectSpeed(p, time, green);

        double work;

        if (type == 3)
            work = min(p.remaining, quantum * speed[level]);
        else
            work = p.remaining;

        double duration = work / speed[level];

        energy += power[level] * duration / 1000;

        time += duration;

        p.remaining -= work;

        if (p.remaining <= 0.0001) {

            p.completion = time;

            p.turnaround = time - p.arrival;

            p.waiting = p.turnaround - p.burst / speed[level];

            done[selected] = true;

            completed++;
        }

        else if (type == 3) {

            // Add newly arrived processes
            for (int i = 0; i < n; i++) {

                if (!done[i] && !added[i] &&
                    input[i].arrival <= time) {

                    ready.push(i);
                    added[i] = true;
                }
            }

            ready.push(selected);
        }
    }

    double avgWait = 0;
    double avgTurn = 0;
    double avgResponse = 0;
    int misses = 0;

    for (int i = 0; i < n; i++) {

        avgWait += input[i].waiting;
        avgTurn += input[i].turnaround;
        avgResponse += input[i].response;
    }

    results.push_back({
        (green ? "Green " : "") +
        string(type == 0 ? "FCFS" :
               type == 1 ? "SJF" :
               type == 2 ? "Priority" : "Round Robin"),

        avgWait / n,
        avgTurn / n,
        avgResponse / n,
        energy,
        misses
    });
}

// Main
int main() {

    int n;

    cout << "GREEN CPU SCHEDULER\n";

    cout << "Number of processes: ";
    cin >> n;

    if (n <= 0 || n > 100) {
        cout << "Invalid number of processes.\n";
        return 1;
    }

    vector<Process> processes(n);

    for (int i = 0; i < n; i++) {

        cout << "\nProcess P" << i + 1 << "\n";

        processes[i].id = i + 1;

        cout << "Arrival: ";
        cin >> processes[i].arrival;

        cout << "Burst: ";
        cin >> processes[i].burst;

        cout << "Priority: ";
        cin >> processes[i].priority;

        if (processes[i].arrival < 0 ||
            processes[i].burst <= 0) {
            cout << "Invalid input.\n";
            return 1;
        }

        processes[i].remaining = processes[i].burst;
    }

    for (int i = 0; i < 4; i++) {

        schedule(processes, i, false);
        schedule(processes, i, true);
    }

    cout << "\nALGORITHM RESULTS\n";

    cout << left << setw(20) << "Algorithm"
         << setw(15) << "Waiting"
         << setw(15) << "Turnaround"
         << setw(15) << "Response"
         << setw(15) << "Energy" << "\n";

    ofstream file("results.csv");

    file << "Algorithm,Waiting,Turnaround,Response,Energy\n";

    for (auto r : results) {

        cout << left << setw(20) << r.name
             << setw(15) << fixed << setprecision(2) << r.waiting
             << setw(15) << r.turnaround
             << setw(15) << r.response
             << setw(15) << r.energy << "\n";

        file << r.name << ","
             << r.waiting << ","
             << r.turnaround << ","
             << r.response << ","
             << r.energy << "\n";
    }

    file.close();

    cout << "\nResults saved to results.csv\n";

    return 0;
}
