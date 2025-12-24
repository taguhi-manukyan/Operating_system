#include <stdio.h>
int main(){
/*Task:

    Declare a string as a character array: char str[] = "Hello";.
    Declare a pointer to the first character of the string.
    Print the string using the pointer and a loop (without using str[i]).
    Count the number of characters in the string using pointer arithmetic.

*/	
	char str[] = "Hello";
	char *strP = str;

	for(int i = 0; i<5; i++){
	printf("%c\n", *(strP+i));
	}

	while(*strP){
		strP++;
	}

	int length = strP - str;
	printf("Length of string is %d\n", length);

	return 0;
}
