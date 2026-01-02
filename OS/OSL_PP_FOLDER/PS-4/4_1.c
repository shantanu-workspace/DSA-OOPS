// Producer–Consumer with POSIX threads, semaphores, and mutex
// Producer = Mr. Simpson (bakes pizzas)
// Consumer = Joey Tribbiani (eats pizzas)
// Buffer size = 5 (bounded counter)
//
// Compile:  gcc -pthread producer_consumer.c -o pc
// Run:      ./pc

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <semaphore.h>
#include <pthread.h>
#include <time.h>

#define BUFFER 5
#define TOT_PIZZA 20

int in = 0 , out = 0, count = 0;
int buffer[BUFFER];

sem_t empty_slots, full_slots;
pthread_mutex_t mtx;

void putPizza(int pizza){
  buffer[in] = pizza;
  in = (in + 1) % BUFFER;
}

int getPizza(){
  int pizza = buffer[out];
  out = (out + 1) % BUFFER;
  return pizza;
}

void* producer(void *arg){
  for(int i = 1 ; i <= TOT_PIZZA; i++){
    sem_wait(&empty_slots);

    pthread_mutex_lock(&mtx);

    putPizza(i);
    count++;
    printf("SIMPSON baked Pizza %d | counter :: in = %d, out = %d\n", i , count , TOT_PIZZA - count);

    pthread_mutex_unlock(&mtx);

    sem_post(&full_slots);
  }

  return NULL;
}

void *consumer(void *arg){
  int eaten = 0 ;
  while(eaten < TOT_PIZZA){
    sem_wait(&full_slots);

    pthread_mutex_lock(&mtx);

    int pizza = getPizza();
    eaten++;
    count--;
    printf("  JOEY ate Pizza %d | counter :: in = %d, out = %d\n", pizza , count , eaten);

    pthread_mutex_unlock(&mtx);

    sem_post(&empty_slots);
  }

  return NULL;
}

int main(){
  pthread_t prod, cons;

  sem_init(&empty_slots, 0, BUFFER);
  sem_init(&full_slots, 0, 0);
  pthread_mutex_init(&mtx, NULL);

  pthread_create(&prod, NULL , producer, NULL);
  pthread_create(&cons, NULL , consumer, NULL);

  pthread_join(prod, NULL);
  pthread_join(cons, NULL);

  //destroy
  sem_destroy(&full_slots);
  sem_destroy(&empty_slots);
  pthread_mutex_destroy(&mtx);

  printf("\n\nAll Pizza BAKED AND EATEN.\n");

  return 1;
}
