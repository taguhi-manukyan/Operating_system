#include <stdio.h>
int main(){
/*Task:

    Declare an array of integers and initialize it with 5 values.
    Use a pointer to traverse the array and print each element.
    Modify the values of the array using pointer arithmetic.
    Print the modified array using both the pointer and the array name.

*/
	int arr[5] = {3,56,76,1,4};
	int *arrPointer = arr;
	printf("Use pointer to traverse the array: \n");
	for(int i = 0; i<5; i++){
	printf("%d\n", *(arrPointer + i));
	}
	
	printf("Array after modification: \n");
	for(int i = 0; i<5; i++){
	*(arrPointer+i) = i + 6;
	}
	
	printf("Print array using pointer: \n");
	for (int i = 0; i<4; i++){
	printf("%d\n", *(arrPointer + i));
	}

	printf("Print array using array name: \n");
	for(int i = 0; i<5; i++){
	printf("%d\n", arr[i]);
	}

	return 0;

}
