#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>
int main(){
/*
    Write a program that creates a child process using fork().
    The child process should print its PID and exit.
    The parent process should print its own PID without waiting for the child to complete.
    Use getpid() to print the PIDs of both the parent and child processes.
*/

	pid_t pid = fork();

	if(pid<0){

		perror("Fork is failed");
		exit(EXIT_FAILURE);

	}
	if(pid==0){

		printf("Child id is %d\n", getpid());
		exit(0);

	}else{

	printf("Parent id is %d\n", getpid());
	}

	return 0;
}
