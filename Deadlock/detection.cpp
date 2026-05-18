#include <iostream>

using namespace std;

int main() {

    int n, m;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resource types: ";
    cin >> m;

    int allocation[10][10];
    int request[10][10];
    int available[10];

    // Input Allocation Matrix
    cout << "\nEnter Allocation Matrix:\n";

    for(int i = 0; i < n; i++) {

        for(int j = 0; j < m; j++) {

            cin >> allocation[i][j];
        }
    }

    // Input Request Matrix
    cout << "\nEnter Request Matrix:\n";

    for(int i = 0; i < n; i++) {

        for(int j = 0; j < m; j++) {

            cin >> request[i][j];
        }
    }

    // Input Available Resources
    cout << "\nEnter Available Resources:\n";

    for(int j = 0; j < m; j++) {

        cin >> available[j];
    }

    bool finish[10];

    // Initially all unfinished
    for(int i = 0; i < n; i++) {

        finish[i] = false;
    }

    int work[10];

    // Copy available to work
    for(int j = 0; j < m; j++) {

        work[j] = available[j];
    }

    bool found = true;

    while(found) {

        found = false;

        for(int i = 0; i < n; i++) {

            if(finish[i] == false) {

                bool possible = true;

                // Check if request <= work
                for(int j = 0; j < m; j++) {

                    if(request[i][j] > work[j]) {

                        possible = false;
                        break;
                    }
                }

                // Process can finish
                if(possible) {

                    // Release allocated resources
                    for(int j = 0; j < m; j++) {

                        work[j] += allocation[i][j];
                    }

                    finish[i] = true;

                    found = true;
                }
            }
        }
    }

    // Check deadlock
    bool deadlock = false;

    cout << "\nProcesses in Deadlock:\n";

    for(int i = 0; i < n; i++) {

        if(finish[i] == false) {

            cout << "P" << i << " ";

            deadlock = true;
        }
    }

    if(deadlock == false) {

        cout << "No Deadlock Detected";
    }

    return 0;
}