//Reader-Writers Problem

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

int readCount = 0;
sem_t db;
pthread_mutex_t mtx;

void *reader(void *arg){
    int id = *(int *)arg;

    pthread_mutex_lock(&mtx);
    readCount++;
    if(readCount == 1){
        sem_wait(&db);
    }

    pthread_mutex_unlock(&mtx);

    printf(" 📖Reader %d is reading the system. \n", id);

    sleep(1);

    pthread_mutex_lock(&mtx);
    readCount--;
    if(readCount == 0){
        sem_post(&db);
    }

    pthread_mutex_unlock(&mtx);

    printf(" ✅ Reader %d has FINISHED reading.\n", id);

    return NULL;
}

void *writer(void *arg){
    int id = *(int *)arg;

    sem_wait(&db);

    printf("    ✍️Writer %d is Updating the Flight system.\n", id);
    sleep(2);
    printf("    ✅Writer %d has finished Updating the system", id);

    sem_post(&db);

    return NULL;
}

int main(){
    pthread_t r[5], w[2];
    int rid[5] = {1,2,3,4,5};
    int wid[2] = {1,2};

    pthread_mutex_init(&mtx, NULL);
    sem_init(&db, 0, 1);

    pthread_create(&r[0], NULL, reader, &rid[0]);
    pthread_create(&r[1], NULL, reader, &rid[1]);
    pthread_create(&r[2], NULL, reader, &rid[2]);
    pthread_create(&r[3], NULL, reader, &rid[3]);
    pthread_create(&r[4], NULL, reader, &rid[4]);
    pthread_create(&w[0], NULL, writer, &wid[0]);
    pthread_create(&w[1], NULL, writer, &wid[1]);

    for(int i = 0 ; i < 5 ; i++){
        pthread_join(r[i], NULL);
    }

    for(int i = 0 ; i < 2 ; i++){
        pthread_join(w[i], NULL);
    }

    sem_destroy(&db);
    pthread_mutex_destroy(&mtx);

    return 0;
}