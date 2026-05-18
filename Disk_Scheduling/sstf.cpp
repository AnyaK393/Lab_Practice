#include <iostream>
#include <cmath>

using namespace std;

int main() {

    int n;

    cout << "Enter number of disk requests: ";
    cin >> n;

    int req[100], visited[100];

    cout << "Enter disk requests:\n";

    for(int i = 0; i < n; i++) {

        cin >> req[i];

        visited[i] = 0;
    }

    int head;

    cout << "Enter initial head position: ";
    cin >> head;

    int totalSeek = 0;

    cout << "\nSeek Sequence: "
         << head;

    for(int i = 0; i < n; i++) {

        int idx = -1;
        int minDist = 9999;

        // Find nearest request
        for(int j = 0; j < n; j++) {

            if(!visited[j]) {

                int dist = abs(req[j] - head);

                if(dist < minDist) {

                    minDist = dist;

                    idx = j;
                }
            }
        }

        visited[idx] = 1;

        totalSeek += abs(req[idx] - head);

        head = req[idx];

        cout << " -> " << head;
    }

    cout << "\n\nTotal Seek Time = "
         << totalSeek;

    return 0;
}