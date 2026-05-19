#include <iostream>
#include <pthread.h>
#include <unistd.h>

using namespace std;

int data = 0;          // Shared data
int readCount = 0;     // Number of readers currently reading

pthread_mutex_t mtx;   // Protects readCount
pthread_mutex_t wrt;   // Controls writer access

// Reader Function
void* reader(void* arg) {

    int id = *(int*)arg;

    while(true) {

        // Entry Section
        pthread_mutex_lock(&mtx);

        readCount++;

        // First reader blocks writer
        if(readCount == 1) {

            pthread_mutex_lock(&wrt);
        }

        pthread_mutex_unlock(&mtx);

        // Critical Section (Reading)
        cout << "Reader "
             << id
             << " is reading data = "
             << data << endl;

        sleep(1);

        // Exit Section
        pthread_mutex_lock(&mtx);

        readCount--;

        // Last reader allows writer
        if(readCount == 0) {

            pthread_mutex_unlock(&wrt);
        }

        pthread_mutex_unlock(&mtx);

        sleep(1);
    }

    pthread_exit(NULL);
}

// Writer Function
void* writer(void* arg) {

    int id = *(int*)arg;

    while(true) {

        // Writer enters
        pthread_mutex_lock(&wrt);

        // Critical Section (Writing)
        data++;

        cout << "Writer "
             << id
             << " is writing data = "
             << data << endl;

        sleep(2);

        // Writer exits
        pthread_mutex_unlock(&wrt);

        sleep(1);
    }

    pthread_exit(NULL);
}

int main() {

    pthread_t r1, r2, w1;

    int id1 = 1;
    int id2 = 2;
    int id3 = 1;

    // Initialize mutexes
    pthread_mutex_init(&mtx, NULL);
    pthread_mutex_init(&wrt, NULL);

    // Create Threads
    pthread_create(&r1, NULL, reader, &id1);

    pthread_create(&r2, NULL, reader, &id2);

    pthread_create(&w1, NULL, writer, &id3);

    // Wait for threads
    pthread_join(r1, NULL);

    pthread_join(r2, NULL);

    pthread_join(w1, NULL);

    // Destroy mutexes
    pthread_mutex_destroy(&mtx);

    pthread_mutex_destroy(&wrt);

    return 0;
}