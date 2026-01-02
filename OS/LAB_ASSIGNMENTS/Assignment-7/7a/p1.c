#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

int main(){
    FILE *fp1, *fp2;
    char input[1024], output[1024];
    // Create FIFOs if not exist
    mkfifo("fifo1", 0666);
    mkfifo("fifo2", 0666);

    while (1){
        printf("Enter a sentence (type \"exit\" to quit):\n");

        if (fgets(input, 1024, stdin) == NULL)
            continue;

        if (strncmp(input, "exit", 4) == 0){
            break;
        }

        // Write input to fifo1
        fp1 = fopen("fifo1", "w");
        if (!fp1){
            perror("fopen fifo1");
            exit(1);
        }

        fprintf(fp1, "%s", input);
        fclose(fp1);
        // Read processed result from fifo2
        fp2 = fopen("fifo2", "r");
        if (!fp2){
            perror("fopen fifo2");
            exit(1);
        }

        while (fgets(output, 1024, fp2)){
            printf("From Process2: %s", output);
        }

        fclose(fp2);
    }
    return 0;
}