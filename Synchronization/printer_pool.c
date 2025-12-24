#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define K 3     
#define N 10    

sem_t printers;
pthread_mutex_t counter_mutex;
int printing_count = 0;

void* print_job(void* arg) {

    long id = (long)arg;
    int rc;
    rc = sem_wait(&printers);
    if (rc != 0) {
        perror("sem_wait failed");
        return NULL;
    }
    rc = pthread_mutex_lock(&counter_mutex);
    if (rc!=0) {
        perror("mutex lock failed");
        sem_post(&printers);
        return NULL;
    }

    printing_count++;
    printf("Thread %ld is printing... (current printing: %d)\n", id, printing_count);

    rc = pthread_mutex_unlock(&counter_mutex);
    if (rc!= 0) {
        perror("mutex unlock failed");
        sem_post(&printers);
        return NULL;
    }

   
    usleep((rand() % 500 + 500) * 1000);

    rc = pthread_mutex_lock(&counter_mutex);
    if (rc != 0) {
        perror("mutex lock failed");
        sem_post(&printers);
        return NULL;
    }
    printing_count--;
    printf("Thread %ld finished printing. (current printing: %d)\n", id, printing_count);

    rc = pthread_mutex_unlock(&counter_mutex);
    if (rc != 0) {
        perror("mutex unlock failed");
        sem_post(&printers);
        return NULL;
    	}

    rc = sem_post(&printers);
    if (rc!=0) {
        perror("sem_post failed");
        return NULL;
    }
    return NULL;
}

int main() {
/*Write a C program using pthreads and semaphores that simulates a pool of printers:

    There are K identical printers (e.g. K = 3).

    Create N threads (print jobs).

    Use a counting semaphore:  sem_t printers; // init to K

    Each print job thread:

        sem_wait(&printers); before “using” a printer.

        Prints a message like “Thread X is printing…”, then usleep(...) to simulate work.

        sem_post(&printers); when done.

    Show in the log that at most K threads are in the “printing” section at the same time (you can maintain a shared counter protected by a mutex to check this).

*/
    pthread_t threads[N];
    int rc;
    rc = sem_init(&printers, 0, K);
    if (rc !=0) {
        perror("sem_init failed");
        exit(1);
    }

    rc = pthread_mutex_init(&counter_mutex,NULL);
    if (rc != 0) {
        perror("mutex init failed");
        sem_destroy(&printers);
        exit(1);
    }

    for (long i = 0; i < N; i++) {
        rc = pthread_create(&threads[i], NULL, print_job, (void*)i);
        if (rc != 0){
            perror("thread create failed");
            exit(1);
        }
    	}

    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&counter_mutex);
    sem_destroy(&printers);

    printf("all print jobs completed\n");
    return 0;
}

