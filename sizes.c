#include <stdio.h>

struct foo1 {
    char c1;
    short s1;
    int i1;
    int* pi1;
    char c2;
    double d1;
    short s2;
    int i2;
    short s3;
    int i3;
};

struct foo2 {
    double d1;
    int i1;
    int i2;
    int i3;
    int* pi1;
    short s1;
    short s2;
    short s3;
    char c1;
    char c2;
};

struct foo3 {
    int i1;
    short s1;
    int* pi1;
    int i2;
    int i3;
    short s2;
    short s3;
    char c1;
    char c2;
    double d1;
};

// Global variable of type struct foo1
struct foo1 mem;

int main() {
    printf("Size of int: %lu bytes\n", sizeof(int));
    printf("Size of char: %lu bytes\n", sizeof(char));
    printf("Size of short: %lu bytes\n", sizeof(short));
    printf("Size of double: %lu bytes\n", sizeof(double));
    printf("Size of int*: %lu bytes\n", sizeof(int*));

    printf("\nSize of struct foo1: %lu bytes\n", sizeof(struct foo1));
    printf("Size of struct foo2: %lu bytes\n", sizeof(struct foo2));
    printf("Size of struct foo3: %lu bytes\n", sizeof(struct foo3));

    return 0;
}
