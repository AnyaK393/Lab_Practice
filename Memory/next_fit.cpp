#include <iostream>

using namespace std;

int main() {

    int nb, np;

    cout << "Enter number of memory blocks: ";
    cin >> nb;

    int block[nb];

    cout << "Enter block sizes:\n";

    for(int i = 0; i < nb; i++) {

        cin >> block[i];
    }

    cout << "Enter number of processes: ";
    cin >> np;

    int process[np];

    cout << "Enter process sizes:\n";

    for(int i = 0; i < np; i++) {

        cin >> process[i];
    }

    int allocation[np];

    for(int i = 0; i < np; i++) {

        allocation[i] = -1;
    }

    int lastAllocated = 0;

    // Next Fit Allocation
    for(int i = 0; i < np; i++) {

        int count = 0;

        int j = lastAllocated;

        while(count < nb) {

            if(block[j] >= process[i]) {

                allocation[i] = j;

                block[j] -= process[i];

                lastAllocated = j;

                break;
            }

            j = (j + 1) % nb;

            count++;
        }
    }

    // Output
    cout << "\nProcess\tSize\tBlock\n";

    for(int i = 0; i < np; i++) {

        cout << "P" << i + 1
             << "\t"
             << process[i]
             << "\t";

        if(allocation[i] != -1)
            cout << allocation[i] + 1;

        else
            cout << "Not Allocated";

        cout << endl;
    }

    return 0;
}