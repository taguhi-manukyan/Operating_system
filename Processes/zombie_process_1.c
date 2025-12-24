#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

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
    if (pid == 0) {
        printf("Child process PID = %d\n", getpid());
        sleep(2);
        printf("Child exiting\n");
        exit(0);
    }
    else {
        printf("Parent process PID = %d, child PID = %d\n", getpid(), pid);
        sleep(10);
        system("ps aux | grep Z");
    }

    return 0;
}
