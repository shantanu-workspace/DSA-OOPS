#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define CHAIRS 3
#define TOTAL_STUDENTS 10

pthread_mutex_t mtx;
sem_t students;
sem_t ta;
int waiting = 0;
int served_students = 0;

void* student(void* id){
    int stud_id = *(int*) id;

    pthread_mutex_lock(&mtx);
    if(waiting < CHAIRS){
        waiting++;
        printf("Student %d is waiting. Waiting count = %d\n", stud_id, waiting);
        sem_post(&students);
        pthread_mutex_unlock(&mtx);

        sem_wait(&ta);  // wait for TA
        printf("Student %d is being helped by the TA.\n", stud_id);
    } else {
        pthread_mutex_unlock(&mtx);
        printf("Student %d found no seat and left.\n", stud_id);
    }

    return NULL;
}

void* teacher(void* arg){
    while(1){
        sem_wait(&students);

        pthread_mutex_lock(&mtx);
        waiting--;
        served_students++;
        pthread_mutex_unlock(&mtx);

        sem_post(&ta);
        printf("TA is helping a student.\n");
        // sleep(1);
        printf("TA finished helping a student.\n");

        if(served_students >= TOTAL_STUDENTS){
            break;  // Stop after helping all students
        }
    }
    return NULL;
}

int main(){
    // srand(time(NULL));

    pthread_mutex_init(&mtx, NULL);
    sem_init(&ta, 0, 0);
    sem_init(&students, 0, 0);

    pthread_t ta_thread;
    pthread_t student_thread[TOTAL_STUDENTS];

    pthread_create(&ta_thread, NULL, teacher, NULL);

    int ids[TOTAL_STUDENTS];
    for(int i = 0; i < TOTAL_STUDENTS; i++){
        ids[i] = i+1;
        pthread_create(&student_thread[i], NULL, student, &ids[i]);
        usleep(100 * 1000); // optional: stagger student arrival slightly
    }

    for(int i = 0; i < TOTAL_STUDENTS; i++){
        pthread_join(student_thread[i], NULL);
    }

    pthread_join(ta_thread, NULL);

    pthread_mutex_destroy(&mtx);
    sem_destroy(&ta);
    sem_destroy(&students);

    printf("\nAll students have been helped. Simulation finished.\n");
    return 0;
}