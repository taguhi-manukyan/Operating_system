#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

#define SIZE 5

int numbers[SIZE] = {1, 2, 3, 4, 5};

void* Square(void* arg) {
    int num = *((int*)arg);
    int square = num * num;
    printf("Square of %d is %d\n", num, square);
    pthread_exit(NULL);
}

int main() {
/*
    Create an array of integers (e.g., [1, 2, 3, 4, 5]).
    For each number in the array, create a thread that calculates its square and prints the result (e.g., "Square of 2 is 4").
    Wait for all threads to finish before the main program exits.
*/
    pthread_t threads[SIZE];
    int i;

    for (i = 0; i < SIZE; i++) {
        int* num_ptr = malloc(sizeof(int));  
        *num_ptr = numbers[i];

        if (pthread_create(&threads[i], NULL, Square, num_ptr) != 0) {
            perror("Failed to create thread");
            exit(1);
        }
    }

    for (i = 0; i < SIZE; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nAll threads finished calculating squares\n");
    return 0;
}
