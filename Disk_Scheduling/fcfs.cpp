#include <iostream>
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

    int head;

    cout << "Enter initial head position: ";
    cin >> head;

    int totalSeek = 0;

    cout << "\nSeek Sequence: "
         << head;

    for(int i = 0; i < n; i++) {

        totalSeek += abs(req[i] - head);

        head = req[i];

        cout << " -> " << head;
    }

    cout << "\n\nTotal Seek Time = "
         << totalSeek;

    return 0;
}