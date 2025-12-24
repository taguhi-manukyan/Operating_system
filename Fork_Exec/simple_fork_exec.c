#include <stdio.h> 
#include <sys/types.h> 
#include <unistd.h>
#include <stdint.h>
#include <sys/wait.h>
int main() 
{
/*
    Write a program that:
        Uses fork to create a child process.
        In the child process, use execl to run the ls command to list the contents of the current directory.
        The parent process should print "Parent process done" after the child process is created.

Expected Output: The directory listing should be printed, followed by the parent's message.
*/ 	
	pid_t pid;
	pid = fork();

	if(pid == 0)
		execl("/bin/ls","ls", NULL);
	else
		wait(NULL);
		printf("Parent proccess done\n");

	return 0; 
}
