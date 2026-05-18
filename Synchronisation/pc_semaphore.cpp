#include <iostream>
#include <thread>
#include <semaphore.h>

using namespace std;

#define BUFFER_SIZE 5

int buffer = 0;

// Semaphores
sem_t mtx;
sem_t empty;
sem_t full;

// Producer Function
void producer() {
    for(int i = 1; i <= 10; i++) {

        sem_wait(&empty);   // Check for empty space
        sem_wait(&mtx);   // Enter critical section

        buffer++;
        cout << "Producer produced item " << i
             << " | Buffer = " << buffer << endl;

        sem_post(&mtx);   // Exit critical section
        sem_post(&full);    // Increase full count
    }
}

// Consumer Function
void consumer() {
    for(int i = 1; i <= 10; i++) {

        sem_wait(&full);    // Check if buffer has item
        sem_wait(&mtx);   // Enter critical section

        cout << "Consumer consumed item " << i
             << " | Buffer = " << buffer << endl;

        buffer--;

        sem_post(&mtx);   // Exit critical section
        sem_post(&empty);   // Increase empty count
    }
}

int main() {

    // Initialize semaphores
    sem_init(&mtx, 0, 1);
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);

    // Create threads
    thread p(producer);
    thread c(consumer);

    // Wait for completion
    p.join();
    c.join();

    // Destroy semaphores
    sem_destroy(&mtx);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}