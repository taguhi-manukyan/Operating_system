#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/time.h>
#include <string.h>

long long balance = 0;

int deposit_threads_count = 4;
int withdraw_threads_count = 4;
long long operations = 100000;

pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

void* deposit_thread(void* arg) {

    int mode = ((int*)arg)[0];
    int long_critical = ((int*)arg)[1];

    for(long long i = 0; i < operations; i++) {
        if(mode == 1) {
            int rc = pthread_mutex_lock(&mutex);
            if(rc != 0) {
                perror("Mutex lock failed");
                return NULL;
            }
            if(long_critical) {
                usleep(100);
            }
            balance++;
            rc = pthread_mutex_unlock(&mutex);
            if(rc != 0) {
                perror("Mutex unlock failed");
                return NULL;
            }
        } else if(mode == 2) {
            int rc = pthread_spin_lock(&spinlock);
            if(rc != 0) {
                perror("Spinlock lock failed");
                return NULL;
            }
            if(long_critical) {
                usleep(100);
            }
            balance++;
            rc = pthread_spin_unlock(&spinlock);
            if(rc != 0) {
                perror("Spinlock unlock failed");
                return NULL;
            }
        } else {
            balance++;
        }
    }
    return NULL;
}

void* withdraw_thread(void* arg) {

    int mode = ((int*)arg)[0];
    int long_critical = ((int*)arg)[1];

    for(long long i = 0; i<operations; i++) {
        if(mode == 1) {
            int rc = pthread_mutex_lock(&mutex);
            if(rc != 0) {
                perror("Mutex lock failed");
                return NULL;
            }
            if(long_critical) {
                usleep(100);
            }
            balance--;
            rc = pthread_mutex_unlock(&mutex);
            if(rc != 0) {
                perror("Mutex unlock failed");
                return NULL;
            }
        } else if(mode == 2) {
            int rc = pthread_spin_lock(&spinlock);
            if(rc != 0) {
                perror("Spinlock lock failed");
                return NULL;
            }
            if(long_critical) {
                usleep(100);
            }
            balance--;
            rc = pthread_spin_unlock(&spinlock);
            if(rc != 0) {
                perror("Spinlock unlock failed");
                return NULL;
            }
        } else {
            balance--;
        }
    }
    return NULL;
}

long timeval_diff(struct timeval start, struct timeval end) {
    return (end.tv_sec - start.tv_sec) * 1000000 + (end.tv_usec - start.tv_usec);
}

void run_test(int mode, int long_critical, const char* mode_name, const char* crit_name) {
    balance = 0;
    int rc;

    if(mode == 1) {
        rc = pthread_mutex_init(&mutex, NULL);
        if(rc != 0) {
            perror("Mutex init failed");
            exit(1);
        }
    }
    if(mode == 2) {
        rc = pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);
        if(rc != 0) {
            perror("Spinlock init failed");
            exit(1);
        }
    }

    pthread_t deposits[deposit_threads_count];
    pthread_t withdraws[withdraw_threads_count];

    int args[2] = {mode, long_critical};

    struct timeval start, end;
    gettimeofday(&start, NULL);

    for(int i = 0; i < deposit_threads_count; i++) {
        rc = pthread_create(&deposits[i], NULL, deposit_thread, args);
        if(rc != 0) {
            perror("Thread creation failed");
            exit(1);
        }
    }

    for(int i = 0; i < withdraw_threads_count; i++) {
        rc = pthread_create(&withdraws[i], NULL, withdraw_thread, args);
        if(rc != 0) {
            perror("Thread creation failed");
            exit(1);
        }
    }

    for(int i = 0; i < deposit_threads_count; i++) {
        rc = pthread_join(deposits[i], NULL);
        if(rc != 0) {
            perror("Thread joining failed");
            exit(1);
        }
    }

    for(int i = 0; i < withdraw_threads_count; i++) {
        rc = pthread_join(withdraws[i], NULL);
        if(rc != 0) {
            perror("Thread joining failed");
            exit(1);
        }
    }

    gettimeofday(&end, NULL);

    if(mode == 1) {
        rc = pthread_mutex_destroy(&mutex);
        if(rc != 0) {
            perror("Mutex destroy failed");
            exit(1);
        }
    }
    if(mode == 2) {
        rc = pthread_spin_destroy(&spinlock);
        if(rc != 0) {
            perror("Spinlock destroy failed");
            exit(1);
        }
    }

    printf("%s + %s critical section -> Final balance = %lld, Elapsed time: %ld µs\n",
           mode_name, crit_name, balance, timeval_diff(start, end));
}

int main() {
/*Write a C program using pthreads that simulates a bank account:

    Global variable: long long balance = 0;

    Create several deposit threads and several withdraw threads:

        Deposit threads repeatedly do balance++;.

        Withdraw threads repeatedly do balance--;.

    Protect balance using:

        either a mutex (pthread_mutex_t),

        or a spinlock (pthread_spinlock_t).

    Choose the mode via a macro or command-line argument (e.g. ./bank mutex / ./bank spin).

    Run in two variants (you can control this also via argument or macro):

        Short critical section: only balance++ / balance-- inside the lock.

        Long critical section: call usleep(100); inside the locked region.

    For each of the 4 cases (mutex+short, spin+short, mutex+long, spin+long):

        Print the final balance (it should be 0).

        Measure runtime approximately using time.
*/
    run_test(1, 0, "Mutex", "short");
    run_test(2, 0, "Spinlock", "short");
    run_test(1, 1, "Mutex", "long");
    run_test(2, 1, "Spinlock", "long");

    return 0;
}

