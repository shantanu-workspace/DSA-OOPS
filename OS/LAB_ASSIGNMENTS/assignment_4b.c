#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

// Common variables
int readcount = 0;     // Keeps count of current number of readers
pthread_mutex_t mutex; // Mutex to protect readcount updates
sem_t wsem;            // For mutual exclusion of writers
int data = 0;          // shared data

// Reader function
void *reader(void *arg){
    int id = *((int *)arg); // reader id from main

    while (1){
        // entry for readers
        pthread_mutex_lock(&mutex);
        readcount++;
        if (readcount == 1){ // if first reader then block writers
            sem_wait(&wsem);
        }

        pthread_mutex_unlock(&mutex);
        printf("Reader %d is reading the data %d\n", id, data);
        sleep(1);
        // exit for readers

        pthread_mutex_lock(&mutex);
        readcount--;

        if (readcount == 0){ // if last reader then allow writers
            sem_post(&wsem);
        }
        
        pthread_mutex_unlock(&mutex);
        sleep(1); // Continue doing something
    }

}

// Writer function
void *writer(void *arg){
    int id = *((int *)arg); // writer id from main

    while (1){
        sem_wait(&wsem); // Request access
        data++;
        printf("Writer %d is writing the data %d\n", id, data);
        sleep(1);
        sem_post(&wsem); // Release access
        sleep(1);        // Continue doing something
    }
}

int main()
{
    // Initialize threads and semaphores
    pthread_mutex_init(&mutex, NULL);
    sem_init(&wsem, 0, 1);
    pthread_t readers[4], writers[2];
    int readers_id[4], writers_id[2];

    // Create reader threads
    for (int i = 0; i < 4; i++){
        readers_id[i] = i + 1;
        pthread_create(&readers[i], NULL, reader, &readers_id[i]);
    }

    // Create writer thread
    for (int i = 0; i < 2; i++){
        writers_id[i] = i + 1;
        pthread_create(&writers[i], NULL, writer, &writers_id[i]);
    }

    // Joining threads
    for (int i = 0; i < 4; i++){
        pthread_join(readers[i], NULL);
    }

    for (int i = 0; i < 2; i++){
        pthread_join(writers[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&mutex);
    sem_destroy(&wsem);

    return 0;
}