#include <iostream>
#include <vector>
using namespace std;

int n, m;
vector<vector<int>> alloc, maxm, need;
vector<int> avail;

// Safety algorithm: returns true if a safe sequence exists
bool isSafe(vector<int> &safeSeq) {
    vector<int> work = avail;
    vector<bool> finish(n, false);
    safeSeq.clear();

    while ((int)safeSeq.size() < n) {
        bool found = false;
        for (int i = 0; i < n; i++) {
            if (finish[i]) continue;
            bool ok = true;
            for (int j = 0; j < m; j++)
                if (need[i][j] > work[j]) { ok = false; break; }
            if (ok) {
                for (int j = 0; j < m; j++) work[j] += alloc[i][j];
                finish[i] = true;
                safeSeq.push_back(i);
                found = true;
            }
        }
        if (!found) return false;   // no process can proceed -> unsafe
    }
    return true;
}

int main() {
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter number of resource types: ";
    cin >> m;

    alloc.assign(n, vector<int>(m));
    maxm.assign(n, vector<int>(m));
    need.assign(n, vector<int>(m));
    avail.assign(m, 0);

    cout << "Enter Allocation matrix (" << n << "x" << m << "):\n";
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) cin >> alloc[i][j];

    cout << "Enter Max matrix (" << n << "x" << m << "):\n";
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) cin >> maxm[i][j];

    cout << "Enter Available resources (" << m << " values):\n";
    for (int j = 0; j < m; j++) cin >> avail[j];

    // Need = Max - Allocation
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) need[i][j] = maxm[i][j] - alloc[i][j];

    cout << "\nNeed Matrix:\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";
        for (int j = 0; j < m; j++) cout << need[i][j] << " ";
        cout << "\n";
    }

    vector<int> seq;
    if (isSafe(seq)) {
        cout << "\nSystem is in a SAFE state.\nSafe sequence: ";
        for (int i = 0; i < n; i++) cout << "P" << seq[i] << (i < n - 1 ? " -> " : "\n");
    } else {
        cout << "\nSystem is in an UNSAFE state (deadlock possible).\n";
        return 0;
    }

    // Resource request part
    char ch;
    cout << "\nDo you want to make a resource request? (y/n): ";
    cin >> ch;
    if (ch == 'y' || ch == 'Y') {
        int p;
        vector<int> req(m);
        cout << "Enter process number: ";
        cin >> p;
        cout << "Enter request (" << m << " values): ";
        for (int j = 0; j < m; j++) cin >> req[j];

        for (int j = 0; j < m; j++)
            if (req[j] > need[p][j]) {
                cout << "Error: process has exceeded its maximum claim.\n";
                return 0;
            }
        for (int j = 0; j < m; j++)
            if (req[j] > avail[j]) {
                cout << "Request cannot be granted now: resources not available, P" << p << " must wait.\n";
                return 0;
            }

        // Pretend to allocate
        for (int j = 0; j < m; j++) {
            avail[j] -= req[j]; alloc[p][j] += req[j]; need[p][j] -= req[j];
        }
        if (isSafe(seq)) {
            cout << "Request CAN be granted. New safe sequence: ";
            for (int i = 0; i < n; i++) cout << "P" << seq[i] << (i < n - 1 ? " -> " : "\n");
        } else {
            cout << "Request CANNOT be granted (system would become unsafe).\n";
        }
    }
    return 0;
}