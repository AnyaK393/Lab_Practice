#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>

using namespace std;

mutex mtx;
condition_variable cv;

int readCount = 0;
bool writing = false;
int data = 0;

// Reader Function
void reader(int id) {

    unique_lock<mutex> lock(mtx);

    // Wait if writer is writing
    cv.wait(lock, [] {
        return !writing;
    });

    readCount++;

    lock.unlock();

    // Reading Section
    cout << "Reader " << id
         << " is reading data = "
         << data << endl;

    lock.lock();

    readCount--;

    if(readCount == 0) {
        cv.notify_all();
    }
}

// Writer Function
void writer(int id) {

    unique_lock<mutex> lock(mtx);

    // Wait until no readers/writer
    cv.wait(lock, [] {
        return readCount == 0 && !writing;
    });

    writing = true;

    // Writing Section
    data++;

    cout << "Writer " << id
         << " is writing data = "
         << data << endl;

    writing = false;

    cv.notify_all();
}

int main() {

    thread r1(reader, 1);
    thread r2(reader, 2);
    thread w1(writer, 1);

    r1.join();
    r2.join();
    w1.join();

    return 0;
}