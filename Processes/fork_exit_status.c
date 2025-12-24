#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(){
/*
    Write a program that creates two child processes using fork().
    Each child process should return a different exit code using exit().
    The parent process should use waitpid() to wait for each child and print their exit status.
    Print whether each child exited normally or with an error
*/    
	int status;
	pid_t pid1 = fork();
	if(pid1<0){
	perror("Fork is failed\n");
	exit(EXIT_FAILURE);
	}
	if(pid1==0){
	
	printf("First child process\n");
	exit(1);
	}else{
	pid_t pid2 = fork();

	if(pid2<0){
	perror("Fork is failed\n");
	exit(EXIT_FAILURE);
	}
	if(pid2 == 0 ){
	printf("Second child process\n");
	exit(2);
	}else{
	pid_t wpid1 = waitpid(pid1, &status, 0);
        if (wpid1 > 0 && WIFEXITED(status)) {
        printf("From parent: Child 1 (PID=%d) exited with status %d\n",
                        wpid1, WEXITSTATUS(status));
	printf("Child 1 exited normally\n");
    }else{
    	printf("Child 1 exited with an error\n");
    }
	pid_t wpid2 = waitpid(pid2, &status, 0);
        if (wpid2 > 0 && WIFEXITED(status)) {
        printf("From parent: Child 2 (PID=%d) exited with status %d\n",
                        wpid2, WEXITSTATUS(status));
    	printf("Child 2 exited normally\n");
	}else{
		printf("Child 2 exited with an error\n");
    
    }
	}
	}
	
	

	return 0;

}
