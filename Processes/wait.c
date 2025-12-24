#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
int main(){
/*
    Modify the program from Assignment 1 to use wait() in the parent process to wait for the child process to complete.
    Add another child process using fork(), and use waitpid() in the parent to wait for a specific child process to finish first.
    Print the exit status of the child processes using the status code returned by wait() and waitpid().
*/	 
	int status;
        pid_t pid1 = fork();

        if(pid1<0){
                perror("Fork is failed");
                exit(EXIT_FAILURE);
        }
        if(pid1==0){
                printf("Child 1 id is %d\n", getpid());
                sleep(3);
		exit(7);		
        }else{

	pid_t pid2 = fork();

	if(pid2<0){
                perror("Fork is failed");
                exit(EXIT_FAILURE);

        }
	if(pid2==0){
                printf("Child 2 id is %d\n", getpid());
                sleep(6);
		exit(8);

        }

	pid_t wpid = waitpid(pid2, &status, 0);
    	if (wpid > 0 && WIFEXITED(status)) {
        printf("From parent: Child 2 (PID=%d) exited with status %d\n",
		       	wpid, WEXITSTATUS(status));
    }

       	wpid = wait(&status);
	if (wpid > 0 && WIFEXITED(status)) {
        printf("From parent: Child 1 (PID=%d) exited with status %d\n",
               wpid, WEXITSTATUS(status));
    }

    printf("From parent: all children done\n");
	}
	return 0;

}

