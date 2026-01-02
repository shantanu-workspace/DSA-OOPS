#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <ctype.h>

void analyze_text(const char *text, char *result){
    int chars = 0, words = 0, lines = 0;
    int in_word = 0;

    for (int i = 0; text[i] != '\0'; i++){
        chars++;
        if (text[i] == '\n')
            lines++;
        if (isspace((unsigned char)text[i])){
            in_word = 0;
        }
        else if (!in_word){
            in_word = 1;
            words++;
        }
    }

    sprintf(result, "Characters: %d\nWords: %d\nLines: %d\n", chars, words, lines);
}

int main(){
    FILE *fp1, *fp2, *file;
    char input[1024], result[1024];
    mkfifo("fifo1", 0666);
    mkfifo("fifo2", 0666);

    while (1){
        // Read sentence from fifo1
        fp1 = fopen("fifo1", "r");

        if (!fp1){
            perror("fopen fifo1");
            exit(1);
        }

        if (!fgets(input, 1024, fp1)){
            fclose(fp1);
            continue;
        }
        fclose(fp1);

        if (strncmp(input, "exit", 4) == 0){
            break;
        }
        // Analyze input text
        analyze_text(input, result);
        // Write analysis to file
        file = fopen("output.txt", "w");

        if (!file){
            perror("fopen output.txt");
            exit(1);
        }
        fprintf(file, "%s", result);
        fclose(file);
        // Send contents of file back through fifo2
        file = fopen("output.txt", "r");
        fp2 = fopen("fifo2", "w");

        if (!file || !fp2){
            perror("fopen");
            exit(1);
        }

        while (fgets(result, 1024, file)){
            fprintf(fp2, "%s", result);
        }

        fclose(file);
        fclose(fp2);
    }
    
    return 0;
}