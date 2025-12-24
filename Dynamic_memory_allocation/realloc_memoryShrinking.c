#include <stdio.h>
#include <stdlib.h>

int main(){
/*Write a C program that:

    Dynamically allocates memory for an array of 10 integers using malloc().
    Lets the user input 10 values.
    Resizes the array using realloc() to only hold 5 integers (shrink the memory).
    Prints the first 5 values of the resized array.
    Frees the memory after use.
*/

	int *arr;
	arr = malloc(10*sizeof(int));
	if(arr == NULL){
		perror("Malloc failed");
		exit(1);
	}

	printf("Enter 10 integers: ");
	for(int i = 0; i<10 ; i++){
		scanf("%d",&arr[i]);
	}	

	arr = (int*)realloc(arr, 5*sizeof(int));
	if(arr == NULL){
                perror("Realloc failed");
                exit(1);
        }


	printf("Array after resizing: ");
	for(int i = 0; i<5 ; i++){
                printf("%d ", arr[i]);
        }
	printf("\n");

	free(arr);
	arr = NULL;



	return 0;}
