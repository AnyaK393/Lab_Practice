#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <cstdlib>

using namespace std;

#define BUFFER_SIZE 5
// #define MAX_ITEMS 10 //avoid infinite 

int buffer[BUFFER_SIZE]; //sahred buffer 
int in = 0, out = 0; //in= item inserted  out=item removed pointer
int buffer_count = 0; //trackes item in buffer


pthread_mutex_t mtx; //mutex variable created 
pthread_cond_t not_full;
pthread_cond_t not_empty;

// Producer Function
void* producer(void* arg) {
    while (true) {
        int item = rand() % 100; // random number btw 0 99

        pthread_mutex_lock(&mtx);  //locks critical section 

        // Wait if buffer is full
        while (buffer_count == BUFFER_SIZE) {
            pthread_cond_wait(&not_full, &mtx);  // if full lock released producer sleeps
        }

        // Insert item
        buffer[in] = item;
        in = (in + 1) % BUFFER_SIZE;  //circular increment 
        buffer_count++;

        cout << "Produced: " << item << endl;

        // Signal consumer
        pthread_cond_signal(&not_empty); //signals consumer buffer is not empty now 

        pthread_mutex_unlock(&mtx);  // unlock critical section 

        sleep(1);
    }

    pthread_exit(NULL);
}

// Consumer Function
void* consumer(void* arg) {
    while (true) {

        pthread_mutex_lock(&mtx);

        // Wait if buffer is empty
        while (buffer_count == 0) { //consumer sleeps lock released automatically 
            pthread_cond_wait(&not_empty, &mtx);
        }

        // Remove item
        int item = buffer[out];
        out = (out + 1) % BUFFER_SIZE;
        buffer_count--;

        cout << "Consumed: " << item << endl;

        // Signal producer
        pthread_cond_signal(&not_full); // signals producer that its not full now has space 

        pthread_mutex_unlock(&mtx);

        sleep(2);
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t prod, cons;  //datatype used to identify a thread _t

    // Initialize mutex and condition variables
    pthread_mutex_init(&mtx, NULL);
    pthread_cond_init(&not_full, NULL);
    pthread_cond_init(&not_empty, NULL);

    // Create threads
    pthread_create(&prod, NULL, producer, NULL); // Thread ID, Default attributes, Function to run, Argument to function
    pthread_create(&cons, NULL, consumer, NULL);

    // Wait for threads to finish
    pthread_join(prod, NULL);
    pthread_join(cons, NULL);

    // Destroy resources
    pthread_mutex_destroy(&mtx); //frees mutex resources 
    pthread_cond_destroy(&not_full); //free condition variable 
    pthread_cond_destroy(&not_empty);

    cout << "\nExecution finished successfully.\n";

    return 0;
}