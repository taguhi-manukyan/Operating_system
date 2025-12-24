#include <stdio.h> 
#include <sys/types.h> 
#include <unistd.h>
#include <stdint.h>
#include <sys/wait.h>
int main() 
{ 	
/*Write a program that:

    Uses fork to create a child process.
    The child process should use execl to run the echo command with an argument (e.g., "Hello from the child process").
    The parent process should print "Parent process done" after the child process is created.
*/
	pid_t pid;
	pid = fork();
	if(pid == 0)
		execl("/bin/echo", "echo","Hello from the child process", NULL);

	waitpid(pid, NULL, 0);

        printf("Parent process done\n");

  

	return 0; 
} 
