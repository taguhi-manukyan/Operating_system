#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

#define THREAD_COUNT 3
#define MAX_NUM 5

void* printNumbers(void* arg) {
    int thread_id = *((int*)arg);
    for (int i = 1; i<=MAX_NUM; i++) {
        printf("Thread %d: %d\n", thread_id, i);
    }
    pthread_exit(NULL);
}

int main() {
/*
    Write a program that creates three threads.
    Each thread should print numbers from 1 to 5, along with its thread ID.
    Observe that the order of printing may vary between runs, showing the concurrent execution.
*/
    pthread_t threads[THREAD_COUNT];
    int thread_ids[THREAD_COUNT] = {1, 2, 3};

    for (int i = 0; i < THREAD_COUNT; i++) {
        if (pthread_create(&threads[i], NULL, printNumbers, &thread_ids[i]) != 0) {
            perror("Fail on thread creation");
            exit(1);
        }
    }

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nAll threads finished printing numbers\n");
    return 0;
}

