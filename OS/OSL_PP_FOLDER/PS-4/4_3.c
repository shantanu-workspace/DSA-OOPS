#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

// Shared resources
FILE *fp;
pthread_mutex_t mutex;
sem_t empty, full;

#define FILE_NAME "data.txt"

// Producer function
void* producer(void* arg) {
    srand(time(NULL));

    for(int i = 0; i < 10; i++) { // Produce 10 items
        int num = rand() % 10;
        int sleep_time = rand() % 100; // 0–99 ms

        sem_wait(&empty); // Wait if file not yet consumed
        pthread_mutex_lock(&mutex); // Lock file access

        // Produce
        fp = fopen(FILE_NAME, "w");
        if (!fp) {
            perror("File open error in Producer");
            exit(1);
        }
        fprintf(fp, "%d\n", num);
        fclose(fp);

        printf("[Producer] Produced: %d (sleeping %d ms)\n", num, sleep_time);

        pthread_mutex_unlock(&mutex);
        sem_post(&full); // Signal consumer data ready

        usleep(sleep_time * 1000); // Sleep for random time
    }

    pthread_exit(NULL);
}

// Consumer function
void* consumer(void* arg) {
    int value;

    for(int i = 0; i < 10; i++) { // Consume 10 items
        sem_wait(&full);  // Wait until producer produces
        pthread_mutex_lock(&mutex);

        // Consume
        fp = fopen(FILE_NAME, "r");
        if (!fp) {
            perror("File open error in Consumer");
            exit(1);
        }

        fscanf(fp, "%d", &value);
        fclose(fp);
        printf("                          [Consumer] Consumed: %d\n", value);

        pthread_mutex_unlock(&mutex);
        sem_post(&empty); // Signal producer file is empty again
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t prodThread, consThread;

    // Initialize mutex and semaphores
    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty, 0, 1); // Initially file is empty, producer can write
    sem_init(&full, 0, 0);  // Initially no data, consumer must wait

    // Remove old file if present
    remove(FILE_NAME);

    // Create threads
    pthread_create(&prodThread, NULL, producer, NULL);
    pthread_create(&consThread, NULL, consumer, NULL);

    // Wait for threads to finish
    pthread_join(prodThread, NULL);
    pthread_join(consThread, NULL);

    // Cleanup
    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    printf("\nAll items produced and consumed successfully ✅\n");

    return 0;
}
