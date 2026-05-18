#include <iostream>

using namespace std;

int main() {

    int pages, frames;

    cout << "Enter number of pages: ";
    cin >> pages;

    int page[100];

    cout << "Enter page reference string:\n";

    for(int i = 0; i < pages; i++) {

        cin >> page[i];
    }

    cout << "Enter number of frames: ";
    cin >> frames;

    int frame[100];
    int used[100];

    for(int i = 0; i < frames; i++) {

        frame[i] = -1;
        used[i] = 0;
    }

    int faults = 0;

    for(int i = 0; i < pages; i++) {

        bool found = false;

        // Page Hit
        for(int j = 0; j < frames; j++) {

            if(frame[j] == page[i]) {

                found = true;

                used[j] = i;

                break;
            }
        }

        // Page Fault
        if(!found) {

            int lru = 0;

            for(int j = 1; j < frames; j++) {

                if(used[j] < used[lru]) {

                    lru = j;
                }
            }

            frame[lru] = page[i];

            used[lru] = i;

            faults++;
        }

        // Display Frames
        cout << "\nFrames: ";

        for(int j = 0; j < frames; j++) {

            cout << frame[j] << " ";
        }
    }

    cout << "\n\nTotal Page Faults = "
         << faults;

    return 0;
}