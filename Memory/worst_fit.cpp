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

    // Worst Fit Allocation
    for(int i = 0; i < np; i++) {

        int worstIdx = -1;

        for(int j = 0; j < nb; j++) {

            if(block[j] >= process[i]) {

                if(worstIdx == -1 ||
                   block[j] > block[worstIdx]) {

                    worstIdx = j;
                }
            }
        }

        if(worstIdx != -1) {

            allocation[i] = worstIdx;

            block[worstIdx] -= process[i];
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