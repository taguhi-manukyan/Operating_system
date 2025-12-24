#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define N 10 

sem_t semA, semB, semC;
pthread_mutex_t print_mutex;

void* thread_A(void* arg) {
    for (int i = 0; i<N; i++) {
        if (sem_wait(&semA) != 0) {
            perror("sem_wait semA failed");
            exit(1);
        }

        if (pthread_mutex_lock(&print_mutex) != 0) {
            perror("mutex lock failed");
            exit(1);
        }
        printf("Thread A: A %d\n", i);
        if (pthread_mutex_unlock(&print_mutex) != 0) {
            perror("mutex unlock failed");
            exit(1);
        }

        if (sem_post(&semB) != 0) {
            perror("sem_post semB failed");
            exit(1);
        	}
    	}
    return NULL;
}

void* thread_B(void* arg) {
    for (int i = 0; i<N; i++) {
        if (sem_wait(&semB) != 0) {
            perror("sem_wait semB failed");
            exit(1);
        }

        if (pthread_mutex_lock(&print_mutex) != 0) {
            perror("mutex lock failed");
            exit(1);
        }
        printf("Thread B: B %d\n", i);
        if (pthread_mutex_unlock(&print_mutex) != 0) {
            perror("mutex unlock failed");
            exit(1);
        }

        if (sem_post(&semC)!=0) {
            perror("sem_post semC failed");
            exit(1);
        	}	
    }
    return NULL;
}

void* thread_C(void* arg) {
    for (int i = 0; i < N; i++) {
        if (sem_wait(&semC) != 0) {
            perror("sem_wait semC failed");
            exit(1);
        }

        if (pthread_mutex_lock(&print_mutex) != 0) {
            perror("mutex lock failed");
            exit(1);
        }
        printf("Thread C: C %d\n", i);
        if (pthread_mutex_unlock(&print_mutex) != 0) {
            perror("mutex unlock failed");
            exit(1);
        	}

        if (sem_post(&semA) != 0) {
            perror("sem_post semA failed");
            exit(1);
        }	}
    return NULL;
}

int main() {

/*Write a C program using pthreads and semaphores that:

    Creates 3 threads: thread_A, thread_B, thread_C.

    Each thread runs a loop from i = 0 to N - 1 and prints, for example:

        Thread A: A i

        Thread B: B i

        Thread C: C i

    The output must always follow this order: A 0 B 0 C 0 A 1 B 1 C 1 ...

    Use only semaphores to enforce ordering (no busy-wait and no sleep() for ordering):

        Example: sem_t semA, semB, semC;

        Initialize so that only A can run first.

        Each thread waits on its own semaphore and posts the next thread’s semaphore.

You may use a mutex only to protect printf if you want cleaner output, but not for ordering.
*/
    pthread_t tA, tB, tC;

    if (pthread_mutex_init(&print_mutex, NULL) != 0) {
        perror("mutex init failed");
        exit(1);
    }

    if (sem_init(&semA, 0, 1)!=0) {
        perror("sem_init semA failed");
        exit(1);
    }
    if (sem_init(&semB, 0, 0)!=0) {
        perror("sem_init semB failed");
        exit(1);
    }
    if (sem_init(&semC, 0, 0)!=0) {
        perror("sem_init semC failed");
        exit(1);
    }

    if (pthread_create(&tA, NULL, thread_A, NULL) != 0) {
        perror("thread_A creation fail");
        exit(1);
    }
    if (pthread_create(&tB, NULL, thread_B, NULL) != 0) {
        perror("thread_B creation fail");
        exit(1);
    }
    if (pthread_create(&tC, NULL, thread_C, NULL) != 0) {
        perror("thread_C creation fail");
        exit(1);
    }

    if (pthread_join(tA, NULL) != 0) {
        perror("thread_A join failed");
        exit(1);
    }
    if (pthread_join(tB, NULL) != 0) {
        perror("thread_B join failed");
        exit(1);
    }
    if (pthread_join(tC, NULL) != 0) {
        perror("thread_C join failed");
        exit(1);
    }

    if (sem_destroy(&semA) != 0) {
        perror("sem_destroy semA failed");
        exit(1);
    }
    if (sem_destroy(&semB) != 0) {
        perror("sem_destroy semB failed");
        exit(1);
    }
    if (sem_destroy(&semC) !=0) {
        perror("sem_destroy semC failed");
        exit(1);
    }

    if (pthread_mutex_destroy(&print_mutex) != 0) {
        perror("mutex destroy failed");
        exit(1);
    }

    return 0;
}

