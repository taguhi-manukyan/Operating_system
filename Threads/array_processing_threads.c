#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

#define SIZE 7
int numbers[SIZE] = {6, 9, 1, 1, 5, 56, 90};

void* partialSum(void* arg) {
    int part = *((int*)arg); 
    int start = 0;
    int end = 0;
    int sum = 0;

    if (part == 0) {
        start = 0;
        end = SIZE / 2;
    } else {
        start = SIZE / 2;
        end = SIZE;
    }

    for (int i = start; i < end; i++) {
        sum += numbers[i];
    }

    printf("Thread %d's Partial sum = %d\n", part + 1,sum);

    pthread_exit(NULL);
}

int main() {
/*
    Create an array of integers with a few values.
    Write a function that calculates the sum of part of this array.
    Use two threads: assign each half of the array to a different thread.
    Each thread should calculate the sum of its half and print it.
*/
    pthread_t thread1;
    pthread_t thread2;
    int part1 = 0;
    int part2 = 1;

    if (pthread_create(&thread1, NULL, partialSum, &part1) != 0 ||
        pthread_create(&thread2, NULL, partialSum, &part2) != 0) {
        perror("Failed on thread creation");
        exit(1);
    }

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    printf("\nAll threads computed their partial sums\n");
    return 0;
}

