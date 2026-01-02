#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

// Function to check if a number is prime
int isPrime(int num) {
    if (num < 2) return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0)
            return 0;
    }
    return 1;
}

int main(int argc, char *argv[]) {
    // Step 1: Check if argument is passed
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <positive_integer>\n", argv[0]);
        exit(1);
    }

    // Step 2: Convert argument to integer and validate
    int n = atoi(argv[1]);
    if (n <= 0) {
        fprintf(stderr, "Error: Please enter a positive integer.\n");
        exit(1);
    }

    // Step 3: Create child process
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    else if (pid == 0) {
        // Child process
        printf("[Child] Generating first %d prime numbers...\n", n);

        // Step 4: Allocate memory dynamically for storing primes
        int *primes = (int *)malloc(n * sizeof(int));
        if (primes == NULL) {
            perror("Memory allocation failed");
            exit(1);
        }

        int count = 0, num = 2;

        // Step 5: Generate primes
        while (count < n) {
            if (isPrime(num)) {
                primes[count++] = num;
            }
            num++;
        }

        // Step 6: Display primes
        printf("[Child] Prime sequence: ");
        for (int i = 0; i < n; i++) {
            printf("%d ", primes[i]);
        }
        printf("\n");

        // Step 7: Free allocated memory
        free(primes);
        printf("[Child] Completed prime generation.\n");
        exit(0);
    }

    else {
        // Parent process
        printf("[Parent] Waiting for child (PID %d) to finish...\n", pid);
        wait(NULL);  // Wait for child to complete
        printf("[Parent] Child process finished. Parent exiting now.\n");
    }

    return 0;
}
