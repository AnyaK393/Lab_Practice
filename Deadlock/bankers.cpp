#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int n, m;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resources: ";
    cin >> m;

    int alloc[10][10], max[10][10], need[10][10];
    int avail[10];

    for (int i = 0; i < n; i++) {
        cout << "Enter Allocation for P" << i << ": ";
        for (int j = 0; j < m; j++)
            cin >> alloc[i][j];
    }

    for (int i = 0; i < n; i++) {
        cout << "Enter Max for P" << i << ": ";
        for (int j = 0; j < m; j++)
            cin >> max[i][j];
    }

    cout << "\nEnter Available Resources:\n";
    for (int j = 0; j < m; j++)
        cin >> avail[j];

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    bool finish[10] = {false};
    int safeSeq[10];
    int work[10];

    for (int i = 0; i < m; i++)
        work[i] = avail[i];

    int count = 0;

    cout << "\nStep | Process | Work Before | Need | Allocation | Work After\n";
    cout << "-------------------------------------------------------------\n";

    int step = 1;

    while (count < n) {
        bool found = false;

        for (int i = 0; i < n; i++) {
            if (!finish[i]) {

                bool possible = true;

                for (int j = 0; j < m; j++) {
                    if (need[i][j] > work[j]) {
                        possible = false;
                        break;
                    }
                }

                if (possible) {

                    cout << setw(4) << step << " |   P" << i << "    | ";

                    for (int j = 0; j < m; j++)
                        cout << work[j] << " ";
                    
                    cout << "   | ";

                    for (int j = 0; j < m; j++)
                        cout << need[i][j] << " ";

                    cout << " | ";

                    for (int j = 0; j < m; j++)
                        cout << alloc[i][j] << " ";

                    cout << " | ";

                    for (int j = 0; j < m; j++)
                        work[j] += alloc[i][j];

                    for (int j = 0; j < m; j++)
                        cout << work[j] << " ";

                    cout << endl;

                    safeSeq[count++] = i;
                    finish[i] = true;
                    found = true;
                    step++;
                }
            }
        }

        if (!found) {
            cout << "\nSystem is NOT in safe state\n";
            return 0;
        }
    }

    cout << "\nSafe Sequence: ";
    for (int i = 0; i < n; i++)
        cout << "P" << safeSeq[i] << " ";

    cout << "\nSystem is in SAFE state\n";

    return 0;
}