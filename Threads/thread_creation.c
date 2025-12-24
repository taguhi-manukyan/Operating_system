#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
void* threadFunction(void* arg){
	int threadId = *((int*)arg);
	printf("Thread %d is running, ID:%lu\n", threadId, pthread_self());
	pthread_exit(NULL);
}

int main(){
/*
    Write a C program that creates three threads.
    Each thread should print a message, including its thread ID, to indicate it is running (e.g., "Thread X is running").
    Ensure the main thread waits for each of the threads to complete using pthread_join.
*/	
	pthread_t threads[3];
	int threadId[3] = {1,2,3};

	for(int i = 0; i<3; i++){
		if(pthread_create(&threads[i],NULL, threadFunction, &threadId[i]) != 0){
		perror("Fail on thread creation");
		exit(1);

		}
	}
	
	for(int i = 0; i<3; i++){
	pthread_join(threads[i], NULL);
	}

	printf("\nAll threads finished execution\n");


	return 0;
}
