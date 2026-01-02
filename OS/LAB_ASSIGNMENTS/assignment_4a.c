#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#define BUFFER_SIZE 5 // Shared buffer size

// Shared data
int buffer[BUFFER_SIZE];
int in = 0;  // index for producer
int out = 0; // index for consumer

// Mutex and Semaphores
pthread_mutex_t mutex;
sem_t full;
sem_t empty;

// Producer function
void *producer(void *arg) {
    int id = *((int *)arg); // Producer id from main
    int item = 0;
    for (int i = 0; i < 5; i++) { // Producers produce 5 times each
        item++;
        sem_wait(&empty); // Wait for empty slot

        // Critical section
        pthread_mutex_lock(&mutex);
        buffer[in] = item;
        printf("Producer %d produced %d at index %d\n", id, item, in);
        
        in = (in + 1) % BUFFER_SIZE; // Circular buffer
        pthread_mutex_unlock(&mutex);
        sem_post(&full); // Signal that current slot is now full
        sleep(1);
    }
    return NULL;
}

// Consumer function
void *consumer(void *arg) {
    int id = *((int *)arg); // Consumer id from main
    int item;

    for (int i = 0; i < 5; i++) {                    // Consumers consume 5 times each
        sem_wait(&full); // Wait for full slot

        // Critical Section
        pthread_mutex_lock(&mutex);
        item = buffer[out];
        printf("Consumer %d consumed %d from index %d\n", id, item, out);

        out = (out + 1) % BUFFER_SIZE; // Circular buffer
        pthread_mutex_unlock(&mutex);
        sem_post(&empty); // Signal that current slot is now empty
        sleep(2);
    }

    return NULL;
}

int main(){
    int num_p, num_c;
    // Take input for number of producers and consumers
    printf("Enter Number Of Producers:");
    scanf("%d", &num_p);
    printf("Enter Number Of Consumers:");
    scanf("%d", &num_c);
    int producers[num_p];
    int consumers[num_c];

    // Initializing semaphores and mutex
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);
    pthread_t prod[num_p];
    pthread_t cons[num_c];

    // Create producer threads
    for (int i = 0; i < num_p; i++) {
        producers[i] = i + 1;
        pthread_create(&prod[i], NULL, producer, &producers[i]);
    }

    // Create conusmer threads
    for (int i = 0; i < num_c; i++) {
        consumers[i] = i + 1;
        pthread_create(&cons[i], NULL, consumer, &consumers[i]);
    }

    // Join threads
    for (int i = 0; i < num_p; i++) {
        pthread_join(prod[i], NULL);
    }

    for (int i = 0; i < num_c; i++) {
        pthread_join(cons[i], NULL);
    }

    // Cleanup
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);
    
    return 0;
}