#include <stdio.h>
int main(){
/*Task:

    Declare an integer variable and a pointer to that variable.
    Declare a pointer to the pointer and initialize it.
    Print the value of the integer using both the pointer and the double-pointer
*/
	int a = 5;
	int *aP = &a;
	int **aPP = &aP;
	printf("Variable using pointer %d\n", *aP);
	printf("Variable using pointer of pointer %d\n", **aPP);
	return 0;

}
