#include<unistd.h>
#include<stdlib.h>
#include<stdio.h>
#include<sys/types.h>
#include<sys/wait.h>

int main(int argc, char* argv[]){
    printf("Child : Recieved array (via execve): ");
    for(int i = 1 ; i < argc ; i++){
        printf("%s ", argv[i]);
    } printf("\n");

    printf("Child : Reversed Array : ");
    for(int i = argc - 1; i > 0; i--){
        printf("%s ", argv[i]);
    } printf("\n");

    return 0;
}