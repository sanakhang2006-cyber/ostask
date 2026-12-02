#include <iostream>
#include <vector>
using namespace std;

// Non-preemptive Priority Scheduling (lower number = higher priority)
int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;
    vector<int> at(n), bt(n), pr(n), ct(n), tat(n), wt(n);
    vector<bool> done(n, false);
    for (int i = 0; i < n; i++) {
        cout << "P" << i + 1 << " arrival time, burst time, priority: ";
        cin >> at[i] >> bt[i] >> pr[i];
    }

    int time = 0, completed = 0;
    vector<pair<int, int>> gantt;   // (process, start time)

    while (completed < n) {
        int idx = -1;
        for (int i = 0; i < n; i++)
            if (!done[i] && at[i] <= time && (idx == -1 || pr[i] < pr[idx])) idx = i;

        if (idx == -1) { time++; continue; }   // CPU idle

        gantt.push_back({idx, time});
        time += bt[idx];
        ct[idx] = time;
        done[idx] = true;
        completed++;
    }

    double totalTAT = 0, totalWT = 0;
    cout << "\nProcess\tAT\tBT\tPri\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        totalTAT += tat[i]; totalWT += wt[i];
        cout << "P" << i + 1 << "\t" << at[i] << "\t" << bt[i] << "\t" << pr[i]
             << "\t" << ct[i] << "\t" << tat[i] << "\t" << wt[i] << "\n";
    }
    cout << "\nGantt Chart:\n";
    for (auto &g : gantt) cout << "| P" << g.first + 1 << " ";
    cout << "|\n";
    for (auto &g : gantt) cout << g.second << "    ";
    cout << time << "\n";
    cout << "\nAverage Turnaround Time = " << totalTAT / n;
    cout << "\nAverage Waiting Time    = " << totalWT / n << endl;
    return 0;
}