#include <stdlib.h>
#include <stdio.h>

int main(){
/*Write a C program that:

    Dynamically allocates memory for an array of 3 strings (char pointers) using malloc().
    Dynamically allocates memory for each string (each string can have up to 50 characters).
    Lets the user input 3 strings.
    Prints the strings.
    Uses realloc() to allow the user to input 2 more strings (resize the array).
    Prints all 5 strings.
    Frees all the allocated memory.
*/

	char **arr;
	arr = malloc(3*sizeof(char*));
	if(arr == NULL){
		perror("Malloc failed");
		exit(1);
	}

	for(int i = 0 ; i<3; i++){
		arr[i] = malloc(50*sizeof(char));
		if(arr[i] == NULL){
                perror("Malloc failed");
                exit(1);
       	 }
	}

	printf("Enter 3 strings: ");
	for(int i = 0 ; i<3; i++){
		scanf("%s", arr[i]);
	}

	arr = realloc(arr, 5*sizeof(char*));
	if(arr==NULL){
		perror("Realloc failed");
		exit(1);
	}
	

    for (int i = 3; i < 5; i++) {
        arr[i] = malloc(50 * sizeof(char));
        if (arr[i]==NULL) {
	       	perror("Malloc failed");
	       	exit(1); }
    }

	printf("Enter 2 more strings: ");
	for(int i = 3 ; i<5; i++){
                scanf("%s", arr[i]);
        }

	printf("All strings: ");
	for(int i = 0 ; i<5; i++){
                printf("%s ",arr[i]);
        }
	printf("\n");


	for (int i = 0; i<5; i++) {
        free(arr[i]);
	arr[i] = NULL;
    }

	free(arr);
	arr = NULL;

	return 0;
}
