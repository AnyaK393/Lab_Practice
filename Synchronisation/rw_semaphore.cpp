#include <iostream>
#include <thread>
#include <semaphore.h>

using namespace std;

sem_t mtx;
sem_t wrt;

int readCount = 0;
int data = 0;

// Reader Function
void reader(int id) {

    // Entry Section
    sem_wait(&mtx);

    readCount++;

    if(readCount == 1) {
        sem_wait(&wrt); // First reader blocks writer
    }

    sem_post(&mtx);

    // Critical Section
    cout << "Reader " << id
         << " is reading data = "
         << data << endl;

    // Exit Section
    sem_wait(&mtx);

    readCount--;

    if(readCount == 0) {
        sem_post(&wrt); // Last reader allows writer
    }

    sem_post(&mtx);
}

// Writer Function
void writer(int id) {

    sem_wait(&wrt);

    data++;

    cout << "Writer " << id
         << " is writing data = "
         << data << endl;

    sem_post(&wrt);
}

int main() {

    sem_init(&mtx, 0, 1);
    sem_init(&wrt, 0, 1);

    thread r1(reader, 1);
    thread r2(reader, 2);
    thread w1(writer, 1);

    r1.join();
    r2.join();
    w1.join();

    sem_destroy(&mtx);
    sem_destroy(&wrt);

    return 0;
}