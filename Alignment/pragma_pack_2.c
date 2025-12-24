#include <stdio.h>
#pragma pack(1)
struct variables{
    char a;
    int b;
    double c;

};
int main(){
/*
    Create a struct with the following fields:
        char a;
        int b;
        double c;
    Without using #pragma pack, print the size of the struct and the addresses of each field.
    Add #pragma pack(1) before the struct definition and print the size and addresses again.
    Compare the two results and explain how #pragma pack affects memory usage.
*/
	struct variables variable;
        printf("Size of struct %zu\n", sizeof(variable));
        printf("\n");
        printf("Address of char is %p\n", &variable.a);
	printf("Address of integer is %p\n", &variable.b);
        printf("Address of double is %p\n", &variable.c);
        




	return 0;
}
