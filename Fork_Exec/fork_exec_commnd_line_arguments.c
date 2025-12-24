#include <stdio.h> 
#include <sys/types.h> 
#include <unistd.h>
#include <stdint.h>
#include <sys/wait.h>
int main() 
{
/*
    Prepare a test.txt file with some text.
    Write a program that:
        Uses fork to create a child process.
        The child process should use execl to run the grep command to search for a specific word (e.g., "main") in a text file (e.g., test.txt).
        The parent process should print "Parent process completed".
*/

	pid_t pid;
	pid = fork();

	if(pid == 0)
		execl("/bin/grep","grep","age","fork_exec_commnd_line_arguments.txt", NULL);

	waitpid(pid, NULL, 0);

        printf("Parent process done\n");


	return 0; 
} 
