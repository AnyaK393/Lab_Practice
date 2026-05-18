#include <iostream>

using namespace std;

int main() {

    int n;

    cout << "Enter number of processes: ";
    cin >> n;

    int at[100], bt[100], rt[100], pr[100];
    int ct[100], tat[100], wt[100];

    // Input Arrival Time, Burst Time and Priority
    for(int i = 0; i < n; i++) {

        cout << "Enter AT, BT and Priority for P"
             << i + 1 << ": ";

        cin >> at[i] >> bt[i] >> pr[i];

        rt[i] = bt[i]; // Remaining Time
    }

    int completed = 0;
    int current_time = 0;

    while(completed < n) {

        int idx = -1;
        int highest_priority = 9999;

        // Find highest priority process
        for(int i = 0; i < n; i++) {

            if(at[i] <= current_time &&
               rt[i] > 0) {

                // Smaller number = Higher Priority
                if(pr[i] < highest_priority) {

                    highest_priority = pr[i];

                    idx = i;
                }
            }
        }

        // Process found
        if(idx != -1) {

            // Execute for 1 unit time
            rt[idx]--;

            current_time++;

            // Process completed
            if(rt[idx] == 0) {

                ct[idx] = current_time;

                tat[idx] = ct[idx] - at[idx];

                wt[idx] = tat[idx] - bt[idx];

                completed++;
            }
        }
        else {

            // CPU Idle
            current_time++;
        }
    }

    // Output Table
    cout << "\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\n";

    float total_tat = 0;
    float total_wt = 0;

    for(int i = 0; i < n; i++) {

        cout << "P" << i + 1 << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << pr[i] << "\t"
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