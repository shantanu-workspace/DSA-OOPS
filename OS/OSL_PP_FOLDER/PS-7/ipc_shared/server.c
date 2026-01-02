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

    printf("Enter the message to send to the client: ");
    fgets(shared_memory, MAX, stdin);

    shared_memory[strcspn(shared_memory, "\n")] = '\0';

    printf("Message Written to the shared memory is: %s\n", shared_memory);

    printf("Waiting for the client to read the message.\n");
    sleep(10);

    shmdt(shared_memory);

    shmctl(shmid, IPC_RMID, NULL);

    printf("Deleting the Shared Memory.\nServer Exiting...\n");
    return 0;
}