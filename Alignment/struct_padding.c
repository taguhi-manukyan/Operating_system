#include <stdio.h>
struct variables1{
        double c;
        int b;
        char a;

};
struct variables2{
        char a;
        double c;
        int b;

};
int main(){
/*Create a struct in C with the following fields in the given order:

    char a;
    int b;
    double c;

Use sizeof() to print the size of the struct and print the addresses of each field using the & operator.
Change the order of the fields (for example, place double first, then int, then char) and observe the size of the struct again.
*/
	struct variables1 variable1;
        printf("Size of double %zu\n", sizeof(variable1.c));
        printf("Size of integer %zu\n", sizeof(variable1.b));
        printf("Size of char %zu\n", sizeof(variable1.a));
        printf("Size of struct %zu\n", sizeof(variable1));
	printf("\n");
	printf("Address of double is %p\n", &variable1.c);
	printf("Address of integer is %p\n", &variable1.b);
	printf("Address of char is %p\n", &variable1.a);
	printf("\n");

	struct variables2 variable2;
        printf("Size of char %zu\n", sizeof(variable2.a));
        printf("Size of double %zu\n", sizeof(variable2.c));
        printf("Size of integer %zu\n", sizeof(variable2.b));
        printf("Size of struct %zu\n", sizeof(variable2));
        printf("\n");
        printf("Address of char is %p\n", &variable2.a);
        printf("Address of double is %p\n", &variable2.c);
        printf("Address of integer is %p\n", &variable2.b);


        return 0;
}

