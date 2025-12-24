#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <ctype.h>

long long counter = 0;
int N = 4;
long long M = 1000000;

pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

int mode = 0;

void* increment_thread(void* arg){
	for(long long i = 0; i<M; i++){

		if(mode == 0){
			counter++;
		}
		else if(mode == 1){
			int rc = pthread_mutex_lock(&mutex);
			if(rc != 0){
			perror("Mutex lock failed");
			return NULL;
			}
			counter++;
			pthread_mutex_unlock(&mutex);
		}
		else if(mode == 2){
			int rc = pthread_spin_lock(&spinlock);
			if(rc != 0){
                        perror("Spinlock failed");
                        return NULL;
                        }
			counter++;
			pthread_spin_unlock(&spinlock);
		}

	}
	return NULL;
}
int main(){
/*Write a C program using pthreads that:

    Has a global variable: long long counter = 0;

    Creates N threads (e.g. 4). Each thread increments counter exactly M times (e.g. 1,000,000).

    Implement three versions (can be three executables or one program with a mode argument):

        (A) No synchronization: threads do counter++; directly.

        (B) With mutex: protect counter++ using pthread_mutex_t.

        (C) With spinlock: protect counter++ using pthread_spinlock_t.

    After joining all threads, print:

        Expected value N * M.

        Actual value of counter.
*/	
	char input;
    	printf("A = No synchronization\n");
    	printf("B = Mutex\n");
    	printf("C = Spinlock\n\n");

    	printf("Enter mode: ");
    if (scanf(" %c", &input) != 1) {
        perror("Failed to read input\n");
        return 1;
    }

	if (input == 'A'){
	       	mode = 0;
	}else if (input == 'B'){
	       	mode = 1;
	}else if (input == 'C'){
	       	mode = 2;
	}else {
		printf("Invalid input\n");
        	return 1;
    }

	int mutex_inited = 0;
	int spin_inited = 0;

	if(mode == 1){
		int rc = pthread_mutex_init(&mutex, NULL);
		if(rc != 0){
			perror("Mutex init failed");
			return 1;
		}
		mutex_inited = 1;
	}else if (mode == 2){
		int rc = pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);
		if (rc != 0){
		perror("Spinlock init failed");
		return 1;
		}
		spin_inited = 1;
	}
	
	pthread_t threads[N];
	int created = 0;

	for(int i = 0; i<N; i++){
	int rc = pthread_create(&threads[i], NULL, increment_thread, NULL );
	if(rc != 0){
	perror("Thread creation failed");
	return 1;}
	}

	created = N;

	for (int i = 0; i < created; i++) {
        int rc = pthread_join(threads[i], NULL);
	if(rc != 0){
		perror("Thread joining failed");
		return 1;
	}
    }

	if(mutex_inited){
		int rc = pthread_mutex_destroy(&mutex);
		if(rc != 0){
		perror("Mutex destroy failed");
		return 1;
		}
	}
	if(spin_inited){
		int rc = pthread_spin_destroy(&spinlock);
		if(rc != 0){
                perror("Spin destroy failed");
                return 1;
                }
	}
	
	long long multiple = (long long) N*M;
	printf("Expected value = %lld\n", multiple);
	printf("Actual value = %lld\n", counter);
	


	return 0;
}
