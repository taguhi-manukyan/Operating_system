#include <stdio.h>
int main(){
/*Task:
    Declare an integer variable and initialize it with a value.
    Declare a pointer variable that points to the integer.
    Print the address of the integer variable using both the variable and the pointer.
    Modify the value of the integer using the pointer and print the new value.

*/
	int age = 21;
	int *agePointer = &age;
	printf("Addres using variable is %p\n", &age);
	printf("Address using pointer is %p\n", agePointer);
	*agePointer = 4;
	printf("Modified value using pointer is %d\n", age);
	return 0;
}
