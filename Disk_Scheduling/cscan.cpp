#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

int main() {

    int n;

    cout << "Enter number of disk requests: ";
    cin >> n;

    int req[100];

    cout << "Enter disk requests:\n";

    for(int i = 0; i < n; i++) {

        cin >> req[i];
    }

    int head, diskSize;

    cout << "Enter initial head position: ";
    cin >> head;

    cout << "Enter disk size: ";
    cin >> diskSize;

    sort(req, req + n);

    int totalSeek = 0;

    cout << "\nSeek Sequence: "
         << head;

    // Move Right
    for(int i = 0; i < n; i++) {

        if(req[i] >= head) {

            totalSeek += abs(req[i] - head);

            head = req[i];

            cout << " -> " << head;
        }
    }

    // Move to end
    totalSeek += abs((diskSize - 1) - head);

    head = diskSize - 1;

    // Jump to start
    totalSeek += diskSize - 1;

    head = 0;

    // Continue right again
    for(int i = 0; i < n; i++) {

        if(req[i] < head || req[i] < req[n - 1]) {

            totalSeek += abs(req[i] - head);

            head = req[i];

            cout << " -> " << head;
        }
    }

    cout << "\n\nTotal Seek Time = "
         << totalSeek;

    return 0;
}