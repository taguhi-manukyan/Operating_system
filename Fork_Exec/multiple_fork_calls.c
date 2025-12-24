#include <stdio.h> 
#include <sys/types.h> 
#include <unistd.h>
#include <stdint.h>

int main() 
{ 	
/*Write a program that:

    Calls multiple  fork syscalls one after another. Check what the process tree looks like.
    Pay attention to the hierarchy of processes, how many parents and children are created
    Sample code:
    #include <stdio.h> 
    #include <sys/types.h> 
    #include <unistd.h> 
    int main() 
    { 
            fork();
     
            fork();
     
            fork();
     
           
            return 0; 
    } 
*/
	printf("Before fork\n");
	pid_t  pid;

	pid = fork(); 
	if(pid == 0)
		printf("Child 1\n");
	else 
		printf("Parent after 1 fork\n");
	printf("pid=%d, ppid=%d\n", getpid(), getppid());
	

	pid = fork();
        if(pid == 0)
                printf("Child 2\n");
        else
                printf("Parent after 2 fork\n");
        printf("pid=%d, ppid=%d\n", getpid(), getppid());
	
	
	pid = fork();
        if(pid == 0)
                printf("Child 3\n");
        else
                printf("Parent after 3 fork\n");
        printf("pid=%d, ppid=%d\n", getpid(), getppid());


	return 0; 
} 
