#include <iostream>
#include <cmath>

using namespace std;

int main() {

    int memorySize, processSize;

    cout << "Enter total memory size: ";
    cin >> memorySize;

    cout << "Enter process size: ";
    cin >> processSize;

    // Find smallest power of 2 block
    int blockSize = 1;

    while(blockSize < processSize) {

        blockSize *= 2;
    }

    cout << "\nSmallest block allocated = "
         << blockSize << endl;

    // Check if allocation possible
    if(blockSize > memorySize) {

        cout << "Memory Allocation Failed\n";
    }
    else {

        cout << "Memory Allocation Successful\n";

        int internalFragmentation =
            blockSize - processSize;

        cout << "Internal Fragmentation = "
             << internalFragmentation
             << endl;
    }

    return 0;
}