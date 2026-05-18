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

    for(int i = 0; i < frames; i++) {

        frame[i] = -1;
    }

    int index = 0;
    int faults = 0;

    for(int i = 0; i < pages; i++) {

        bool found = false;

        // Check page hit
        for(int j = 0; j < frames; j++) {

            if(frame[j] == page[i]) {

                found = true;
                break;
            }
        }

        // Page Fault
        if(!found) {

            frame[index] = page[i];

            index = (index + 1) % frames;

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