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

    int faults = 0;

    for(int i = 0; i < pages; i++) {

        bool found = false;

        // Page Hit
        for(int j = 0; j < frames; j++) {

            if(frame[j] == page[i]) {

                found = true;
                break;
            }
        }

        // Page Fault
        if(!found) {

            int pos = -1;
            int farthest = i;

            for(int j = 0; j < frames; j++) {

                int k;

                for(k = i + 1; k < pages; k++) {

                    if(frame[j] == page[k]) {

                        if(k > farthest) {

                            farthest = k;
                            pos = j;
                        }

                        break;
                    }
                }

                // Page not used again
                if(k == pages) {

                    pos = j;
                    break;
                }
            }

            // Empty frame
            if(pos == -1) {

                pos = 0;
            }

            frame[pos] = page[i];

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