#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    int n, tq;
    cout << "Enter number of processes: ";
    cin >> n;
    vector<int> at(n), bt(n), rem(n), ct(n), tat(n), wt(n);
    for (int i = 0; i < n; i++) {
        cout << "P" << i + 1 << " arrival time and burst time: ";
        cin >> at[i] >> bt[i];
        rem[i] = bt[i];
    }
    cout << "Enter time quantum: ";
    cin >> tq;

    queue<int> q;
    vector<bool> inQ(n, false);
    int time = 0, done = 0;
    vector<pair<int, int>> gantt;   // (process, start time)

    // start at the earliest arrival
    int first = 0;
    for (int i = 1; i < n; i++) if (at[i] < at[first]) first = i;
    time = at[first];
    q.push(first); inQ[first] = true;

    while (done < n) {
        if (q.empty()) {                       // CPU idle, jump to next arrival
            int nxt = -1;
            for (int i = 0; i < n; i++)
                if (rem[i] > 0 && !inQ[i] && (nxt == -1 || at[i] < at[nxt])) nxt = i;
            time = at[nxt];
            q.push(nxt); inQ[nxt] = true;
        }
        int p = q.front(); q.pop();
        gantt.push_back({p, time});
        int run = min(tq, rem[p]);
        time += run;
        rem[p] -= run;

        // add newly arrived processes before re-queueing the current one
        for (int i = 0; i < n; i++)
            if (!inQ[i] && rem[i] > 0 && at[i] <= time) { q.push(i); inQ[i] = true; }

        if (rem[p] > 0) q.push(p);
        else { ct[p] = time; done++; }
    }

    double totalTAT = 0, totalWT = 0;
    cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        totalTAT += tat[i]; totalWT += wt[i];
        cout << "P" << i + 1 << "\t" << at[i] << "\t" << bt[i] << "\t"
             << ct[i] << "\t" << tat[i] << "\t" << wt[i] << "\n";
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