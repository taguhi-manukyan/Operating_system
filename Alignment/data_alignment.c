#include <stdio.h>
int main(){
/*
    Write a C program where you declare variables of the following types: int, char, double, and short.
    Use sizeof() to print the size of each data type.
    Print the addresses of each variable using the & operator.
    Observe and compare the addresses of these variables.
*/
	int i;
	char c;
	double d;
	short s;
	printf("Size of integer is %zu\n", sizeof(i));
	printf("Address of integer is %p\n", &i);

	printf("Size of char is %zu\n", sizeof(c));
        printf("Address of char is %p\n", &c);

	printf("Size of double is %zu\n", sizeof(d));
        printf("Address of double is %p\n", &d);

	printf("Size of short is %zu\n", sizeof(s));
        printf("Address of short is %p\n", &s);


	return 0;

}
