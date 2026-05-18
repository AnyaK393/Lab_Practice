#include <iostream>

using namespace std;

int main() {

    int n;

    cout << "Enter number of processes: ";
    cin >> n;

    int at[100], bt[100];
    int ct[100], tat[100], wt[100];
    int done[100];

    // Input AT and BT
    for(int i = 0; i < n; i++) {

        cout << "Enter AT and BT for P"
             << i + 1 << ": ";

        cin >> at[i] >> bt[i];

        done[i] = 0;
    }

    int completed = 0;
    int current_time = 0;

    while(completed < n) {

        int idx = -1;
        int min_bt = 9999;

        // Find shortest job among arrived processes
        for(int i = 0; i < n; i++) {

            if(at[i] <= current_time &&
               done[i] == 0) {

                if(bt[i] < min_bt) {

                    min_bt = bt[i];

                    idx = i;
                }
            }
        }

        // If process found
        if(idx != -1) {

            current_time += bt[idx];

            ct[idx] = current_time;

            tat[idx] = ct[idx] - at[idx];

            wt[idx] = tat[idx] - bt[idx];

            done[idx] = 1;

            completed++;
        }
        else {

            // CPU Idle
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