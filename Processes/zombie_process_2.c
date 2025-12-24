#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
/*
    Write a program that creates a child process but does not use wait() in the parent.
    Use the  htop, top  or ps commands to observe the child process becoming a zombie.
    Modify the program to use wait() in the parent to prevent the child from becoming a zombie.
    Explain how wait() and waitpid() prevent zombie processes.
*/
    	pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0) {
        printf("Child process PID = %d\n", getpid());
        sleep(2);
        exit(0);
    }
    else {
        int status;
        pid_t wpid = wait(&status);
        printf("Parent PID = %d waited for child PID = %d, status = %d\n",
               getpid(), wpid, WEXITSTATUS(status));
        sleep(5);
	system("ps aux | grep Z");
    }

    return 0;
}
