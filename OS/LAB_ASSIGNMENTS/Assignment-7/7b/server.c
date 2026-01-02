#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <unistd.h>
#define SHM_KEY 0x1234 // Key for shared memory
#define SHM_SIZE 1024  // Size of shared memory segment

int main()
{
    int shmid;
    char *shmaddr;

    // Create shared memory segment
    shmid = shmget(SHM_KEY, SHM_SIZE, IPC_CREAT | 0666);
    if (shmid < 0){
        perror("shmget");
        exit(1);
    }

    // Attach the shared memory segment
    shmaddr = (char *)shmat(shmid, NULL, 0);
    if (shmaddr == (char *)-1){
        perror("shmat");
        exit(1);
    }

    // Write message to shared memory
    const char *message = "Hello from Server via Shared Memory!";
    strncpy(shmaddr, message, SHM_SIZE);
    printf("Server: Message written to shared memory.\n");

    // Keep the server alive for a while so client can read
    printf("Server: Sleeping for 30 seconds...\n");
    sleep(30);

    // Detach the shared memory segment
    if (shmdt(shmaddr) == -1){
        perror("shmdt");
        exit(1);
    }

    // Optionally, destroy the shared memory segment
    if (shmctl(shmid, IPC_RMID, NULL) == -1){
        perror("shmctl");
        exit(1);
    }

    printf("Server: Shared memory cleaned up and exiting.\n");
    return 0;
}