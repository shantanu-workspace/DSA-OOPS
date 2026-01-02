#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <string.h>
#define MAX 1024

int main(){
    key_t key = ftok("progfile", 65);

    int shmid = shmget(key, MAX, 0666 | IPC_CREAT);
    
    char *shared_memory = (char *) shmat(shmid, NULL, 0);

    printf("This is the Message From the Server to the Client: %s\n", shared_memory);

    shmdt(shared_memory);

    printf("Client Exiting...\n");
    return 0;
}