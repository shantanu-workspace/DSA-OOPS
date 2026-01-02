#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#define SHM_KEY 0x1234
#define SHM_SIZE 1024

int main(){
    int shmid;
    char *shmaddr;

    // Locate the shared memory segment
    shmid = shmget(SHM_KEY, SHM_SIZE, 0666);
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

    // Read and print the message from shared memory
    printf("Client: Message read from shared memory: \"%s\"\n", shmaddr);

    // Detach the shared memory segment
    if (shmdt(shmaddr) == -1){
        perror("shmdt");
        exit(1);
    }

    return 0;
}