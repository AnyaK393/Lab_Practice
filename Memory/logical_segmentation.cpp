#include <iostream>

using namespace std;

int main() {

    int numSegments;

    cout << "Enter number of segments: ";
    cin >> numSegments;

    int base[numSegments];
    int limit[numSegments];

    // Input Base and Limit for each segment
    cout << "\nEnter Base Address and Limit for each segment:\n";

    for(int i = 0; i < numSegments; i++) {

        cout << "\nSegment " << i << ":\n";

        cout << "Base Address: ";
        cin >> base[i];

        cout << "Limit: ";
        cin >> limit[i];
    }

    int segmentNumber, offset;

    // Input Logical Address
    cout << "\nEnter Segment Number: ";
    cin >> segmentNumber;

    cout << "Enter Offset: ";
    cin >> offset;

    // Check valid segment
    if(segmentNumber >= numSegments) {

        cout << "\nInvalid Segment Number\n";

        return 0;
    }

    // Check offset within limit
    if(offset >= limit[segmentNumber]) {

        cout << "\nAddressing Error: Offset exceeds segment limit\n";

        return 0;
    }

    // Physical Address Calculation
    int physicalAddress =
        base[segmentNumber] + offset;

    // Output
    cout << "\n--- Address Translation ---\n";

    cout << "Segment Number: "
         << segmentNumber << endl;

    cout << "Offset: "
         << offset << endl;

    cout << "Base Address: "
         << base[segmentNumber] << endl;

    cout << "Limit: "
         << limit[segmentNumber] << endl;

    cout << "Physical Address: "
         << physicalAddress << endl;

    return 0;
}