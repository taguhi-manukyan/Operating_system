#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <unistd.h>
void firstFunction();
void secondFunction();

int main(){
/*
    Write a program that registers two functions using atexit().
    The functions should print messages when the program terminates.
    Test the program by calling exit() in different locations and observing the order of function calls.
    Explain how atexit() can be useful in real-world applications.
*/
	atexit(firstFunction);
	atexit(secondFunction);
	pid_t pid1 = fork();
	
	if(pid1<0){
		perror("Fork is failed");
		exit(EXIT_FAILURE);
	}
	if(pid1 == 0){
	printf("First child process is running\n");
	exit(2);
	}else{

	pid_t pid2 = fork();
	if(pid2<0){
                perror("Fork is failed");
                exit(EXIT_FAILURE);
        }

	if(pid2 == 0){
	printf("Second child process is running\n");
	exit(4);
	}
	}

	printf("Parent proccess is running\n");
	return 0;

}

void firstFunction(){

printf("1\n");

}
void secondFunction(){

printf("2\n");
}
