#include <iostream>
#include <iomanip>

using namespace std;

int main() {

    int n;

    cout << "Enter number of processes: ";
    cin >> n;

    int at[n], bt[n];
    int ct[n], tat[n], wt[n];

    // Input Arrival Time and Burst Time
    for(int i = 0; i < n; i++) {

        cout << "\nEnter Arrival Time of P"
             << i + 1 << ": ";

        cin >> at[i];

        cout << "Enter Burst Time of P"
             << i + 1 << ": ";

        cin >> bt[i];
    }

    // FCFS Scheduling

    // First Process
    ct[0] = at[0] + bt[0];

    tat[0] = ct[0] - at[0];

    wt[0] = tat[0] - bt[0];

    // Remaining Processes
    for(int i = 1; i < n; i++) {

        // CPU waits if process arrives late
        if(ct[i - 1] < at[i]) {

            ct[i] = at[i] + bt[i];
        }
        else {

            ct[i] = ct[i - 1] + bt[i];
        }

        tat[i] = ct[i] - at[i];

        wt[i] = tat[i] - bt[i];
    }

    // Display Table
    cout << "\n==============================================================\n";

    cout << left
         << setw(10) << "Process"
         << setw(10) << "AT"
         << setw(10) << "BT"
         << setw(10) << "CT"
         << setw(10) << "TAT"
         << setw(10) << "WT";

    cout << "\n==============================================================\n";

    float totalTAT = 0;
    float totalWT = 0;

    for(int i = 0; i < n; i++) {

        cout << left
             << setw(10) << ("P" + to_string(i + 1))
             << setw(10) << at[i]
             << setw(10) << bt[i]
             << setw(10) << ct[i]
             << setw(10) << tat[i]
             << setw(10) << wt[i]
             << endl;

        totalTAT += tat[i];
        totalWT += wt[i];
    }

    // Average Calculation
    float avgTAT = totalTAT / n;
    float avgWT = totalWT / n;

    cout << "==============================================================\n";

    cout << "\nAverage Turnaround Time = "
         << avgTAT << endl;

    cout << "Average Waiting Time = "
         << avgWT << endl;

    // Gantt Chart
    cout << "\n================ GANTT CHART ================\n\n";

    cout << "|";

    for(int i = 0; i < n; i++) {

        cout << "  P" << i + 1 << "  |";
    }

    cout << "\n";

    // Print Timeline
    cout << at[0];

    for(int i = 0; i < n; i++) {

        cout << setw(7) << ct[i];
    }

    cout << endl;

    return 0;
}