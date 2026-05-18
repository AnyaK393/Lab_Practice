#include <iostream>

using namespace std;

int main() {

    int n, tq;

    cout << "Enter number of processes: ";
    cin >> n;

    int at[100], bt[100], rt[100];
    int ct[100], tat[100], wt[100];

    // Input Arrival Time and Burst Time
    for(int i = 0; i < n; i++) {

        cout << "Enter AT and BT for P"
             << i + 1 << ": ";

        cin >> at[i] >> bt[i];

        rt[i] = bt[i]; // Remaining Time
    }

    cout << "Enter Time Quantum: ";
    cin >> tq;

    int completed = 0;
    int current_time = 0;

    while(completed < n) {

        bool executed = false;

        for(int i = 0; i < n; i++) {

            // Process has arrived and not completed
            if(at[i] <= current_time &&
               rt[i] > 0) {

                executed = true;

                // If remaining time greater than quantum
                if(rt[i] > tq) {

                    current_time += tq;

                    rt[i] -= tq;
                }
                else {

                    // Process completes
                    current_time += rt[i];

                    ct[i] = current_time;

                    rt[i] = 0;

                    tat[i] = ct[i] - at[i];

                    wt[i] = tat[i] - bt[i];

                    completed++;
                }
            }
        }

        // CPU Idle
        if(!executed) {

            current_time++;
        }
    }

    // Output Table
    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";

    float total_tat = 0;
    float total_wt = 0;

    for(int i = 0; i < n; i++) {

        cout << "P" << i + 1 << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;

        total_tat += tat[i];
        total_wt += wt[i];
    }

    cout << "\nAverage TAT = "
         << total_tat / n;

    cout << "\nAverage WT = "
         << total_wt / n;

    return 0;
}