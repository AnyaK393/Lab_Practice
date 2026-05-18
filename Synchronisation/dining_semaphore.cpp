#include <iostream>
#include <thread>
#include <semaphore.h>

using namespace std;

#define N 5

// One semaphore for each fork
sem_t forkSem[N];

// Philosopher Function
void philosopher(int id) {

    // Left and Right fork numbers
    int left = id;
    int right = (id + 1) % N;

    cout << "Philosopher "
         << id
         << " is thinking\n";

    // Pick left fork
    sem_wait(&forkSem[left]);

    cout << "Philosopher "
         << id
         << " picked LEFT fork "
         << left << endl;

    // Pick right fork
    sem_wait(&forkSem[right]);

    cout << "Philosopher "
         << id
         << " picked RIGHT fork "
         << right << endl;

    // Eating
    cout << "Philosopher "
         << id
         << " is eating\n";

    // Put down right fork
    sem_post(&forkSem[right]);

    // Put down left fork
    sem_post(&forkSem[left]);

    cout << "Philosopher "
         << id
         << " finished eating\n";
}

int main() {

    thread ph[N];

    // Initialize all forks
    for(int i = 0; i < N; i++) {
        sem_init(&forkSem[i], 0, 1);
    }

    // Create philosopher threads
    for(int i = 0; i < N; i++) {
        ph[i] = thread(philosopher, i);
    }

    // Wait for all philosophers
    for(int i = 0; i < N; i++) {
        ph[i].join();
    }

    // Destroy semaphores
    for(int i = 0; i < N; i++) {
        sem_destroy(&forkSem[i]);
    }

    return 0;
}