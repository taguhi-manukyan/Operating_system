#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define BUFFER_SIZE 8
#define PRODUCER_COUNT 3
#define CONSUMER_COUNT 2
#define ITEMS_PER_PRODUCER 10

int buffer[BUFFER_SIZE];
int in_pos = 0;
int out_pos = 0;

int total_produced = 0;
int total_consumed = 0;
const int TOTAL_ITEMS = PRODUCER_COUNT * ITEMS_PER_PRODUCER;

pthread_mutex_t buffer_mutex;
sem_t empty_slots;
sem_t full_slots;

void* producer_thread(void* arg) {

    long id = (long)arg;
    for (int i = 0; i<ITEMS_PER_PRODUCER; i++) {
        if (sem_wait(&empty_slots) != 0) {
            perror("sem_wait empty_slots fail");
            return NULL;
        }

        if (pthread_mutex_lock(&buffer_mutex)!= 0) {
            perror("mutex lock producer fail");
            return NULL;
        }
        buffer[in_pos] = i;
        in_pos = (in_pos + 1) % BUFFER_SIZE;
        total_produced++;
        printf("Produced: %d by producer %ld\n", i, id);

        if (pthread_mutex_unlock(&buffer_mutex) != 0) {
            perror("mutex unlock producer fail");
            return NULL;
        }
        if (sem_post(&full_slots) != 0) {
            perror("sem_post full_slots fail");
            return NULL;
        	}
    }
    return NULL;
}

void* consumer_thread(void* arg) {
    while (1) {
        if (sem_wait(&full_slots) != 0) {
            perror("sem_wait full_slots fail");
            return NULL;
        }
        if (pthread_mutex_lock(&buffer_mutex) != 0) {
            perror("mutex lock consumer fail");
            return NULL;
        }
        if (total_consumed >=TOTAL_ITEMS) {
            if (pthread_mutex_unlock(&buffer_mutex) != 0) {
                perror("mutex unlock consumer fail");
            }
            if (sem_post(&full_slots) != 0) {
                perror("sem_post full_slots");
            }
            break;
        }

        int item = buffer[out_pos];
        out_pos = (out_pos + 1) % BUFFER_SIZE;
        total_consumed++;
        printf("Consumed: %d\n", item);

        if (pthread_mutex_unlock(&buffer_mutex) != 0) {
            perror("mutex unlock consumer fail");
            return NULL;
        }

        if (sem_post(&empty_slots) != 0) {
            perror("sem_post empty_slots fail");
            return NULL;
        }
    }
    return NULL;
}

int main() {
/*Write a C program using pthreads and POSIX semaphores that implements producer–consumer:

    Use a fixed-size integer buffer: 

#define BUFFER_SIZE 8
int buffer[BUFFER_SIZE];
int in_pos = 0;
int out_pos = 0;

    Create P producer threads and C consumer threads.

    Use:

        sem_t empty_slots; – initialized to BUFFER_SIZE.

        sem_t full_slots; – initialized to 0.

        pthread_mutex_t buffer_mutex; – protects buffer, in_pos, and out_pos.

    Producers:

        Wait on empty_slots (sem_wait).

        Lock buffer_mutex.

        Write an integer into buffer[in_pos], advance in_pos circularly.

        Unlock buffer_mutex.

        Post full_slots (sem_post).

    Consumers:

        Wait on full_slots.

        Lock buffer_mutex.

        Read an integer from buffer[out_pos], advance out_pos circularly.

        Unlock buffer_mutex.

        Post empty_slots.

    Stop the program when a fixed total number of items (e.g. P * K) has been produced and consumed.
*/
    pthread_t producers[PRODUCER_COUNT];
    pthread_t consumers[CONSUMER_COUNT];

    if (pthread_mutex_init(&buffer_mutex, NULL) != 0) {
        perror("mutex init failed");
        exit(1);
    }

    if (sem_init(&empty_slots, 0, BUFFER_SIZE)!= 0) {
        perror("sem_init empty_slots failed");
        exit(1);
    }

    if (sem_init(&full_slots, 0,0) != 0) {
        perror("sem_init full_slots failed");
        exit(1);
    }

    for (long i = 0; i < PRODUCER_COUNT; i++) {
        if (pthread_create(&producers[i],NULL, producer_thread, (void*)i) != 0) {
            perror("producer thread create fail");
            exit(1);
        }
   	 }	

    for (int i = 0; i < CONSUMER_COUNT; i++) {
        if (pthread_create(&consumers[i], NULL, consumer_thread, NULL)!=0) {
            perror("consumer thread create fail");
            exit(1);
        }
    }

    for (int i = 0; i < PRODUCER_COUNT; i++) {
        pthread_join(producers[i], NULL);
    }
    for (int i = 0; i < CONSUMER_COUNT; i++) {
        sem_post(&full_slots);
    }
    for (int i = 0; i < CONSUMER_COUNT; i++) {
        pthread_join(consumers[i], NULL);
    }

    pthread_mutex_destroy(&buffer_mutex);
    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);

    return 0;
}

