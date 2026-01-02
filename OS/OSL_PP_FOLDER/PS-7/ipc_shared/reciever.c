#include <stdio.h>
#include <stdlib.h>
#include <sys/msg.h>
#include <sys/ipc.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>

struct message_buffer {
    long type;
    char msg[1024];  // still static here because message size varies
};

int main() {
    key_t key;
    struct message_buffer message;
    int msgid;

    key = ftok("progfile", 65);
    if (key == -1) {
        perror("Key generation failed");
        exit(1);
    }

    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("Queue access failed");
        exit(1);
    }

    printf("Receiver Process Started (PID: %d)\n", getpid());
    printf("---------------------------------------------\n");

    while (1) {
        if (msgrcv(msgid, &message, sizeof(message.msg), 0, 0) == -1) {
            perror("Failed to receive message");
            exit(1);
        }

        if (strcmp(message.msg, "exit") == 0) {
            printf("Receiver exiting and cleaning up message queue...\n");
            break;
        }

        for (int i = 0; message.msg[i] != '\0'; i++) {
            message.msg[i] = toupper(message.msg[i]);
        }

        printf("Received [Type %ld]: %s\n", message.type, message.msg);
    }

    msgctl(msgid, IPC_RMID, NULL);
    return 0;
}
