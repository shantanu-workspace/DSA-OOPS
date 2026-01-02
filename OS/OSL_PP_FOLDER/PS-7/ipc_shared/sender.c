#include <stdio.h>
#include <stdlib.h>
#include <sys/msg.h>
#include <sys/ipc.h>
#include <string.h>
#include <unistd.h>
#define MAX 1024

struct message_buffer {
    long type;
    char msg[MAX];  
};

int main() {
    key_t key;
    struct message_buffer message;
    int msgid;
    int msg_type = 1;

    key = ftok("progfile", 65);
    if (key == -1) {
        perror("Key generation failed");
        exit(1);
    }

    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("Queue creation failed");
        exit(1);
    }

    printf("Sender Process Started (PID: %d)\n", getpid());
    printf("---------------------------------------------\n");

    while (1) {
        printf("Enter the Message (type 'exit' to quit): ");
        fflush(stdout);
        fgets(message.msg, MAX, stdin);
        
        message.msg[strcspn(message.msg, "\n")] = '\0';

        message.type = msg_type++;

        if (msgsnd(msgid, &message, sizeof(message.msg), 0) == -1) {
            perror("Message not sent");
            exit(1);
        }

        if (strcmp(message.msg, "exit") == 0) {
            printf("Sender exiting...\n");
            break;
        }
    }

    return 0;
}
