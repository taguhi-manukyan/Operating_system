#include <stdio.h>

void swap(int *a, int *b){

	printf("Numbers before swap:a = %d, b = %d \n", *a, *b);
	int c = *a;
	*a = *b;
	*b = c;
	

}
int main(){
/*Task:

    Write a function swap(int *a, int *b) that swaps two integer values using pointers.
    In the main() function, call swap() and pass the addresses of two integers.
    Print the values of the integers before and after the swap.

*/
	int a = 5;
	int b = 7;
	swap(&a, &b);
	printf("Numbers after swap:a = %d, b = %d \n", a,b);
	return 0;
}
