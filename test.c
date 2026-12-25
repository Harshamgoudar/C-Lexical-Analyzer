#include <stdio.h>
#define MAX 100

// Single line comment

/* This is a
   multi-line comment */

int main()
{
    // Variable declarations
    int a = 10;
    int b = 20;
    int sum = 0;

    float c = 10.5;
    double d = 25.75;

    char ch = 'A';

    // Arithmetic operators
    sum = a + b;
    sum = a - b;
    sum = a * b;
    sum = a / b;
    sum = a % b;

    // Increment and decrement
    a++;
    b--;

    // Relational operators
    if (a > b)
    {
        printf("A is greater");
    }

    if (a < b)
    {
        printf("B is greater");
    }

    if (a >= b)
    {
        printf("Greater or equal");
    }

    if (a <= b)
    {
        printf("Less or equal");
    }

    if (a == b)
    {
        printf("Equal");
    }

    if (a != b)
    {
        printf("Not equal");
    }

    // Logical operators
    if (a > 0 && b > 0)
    {
        printf("Both positive");
    }

    if (a > 0 || b > 0)
    {
        printf("At least one positive");
    }

    // Assignment operators
    a += 5;
    b -= 2;
    a *= 2;
    b /= 2;

    // For loop
    for (int i = 0; i < 5; i++)
    {
        printf("Hello World");
    }

    // While loop
    while (a < MAX)
    {
        a++;
    }

    // Array
    int arr[5] = {10, 20, 30, 40, 50};

    // Pointer
    int *ptr = &a;

    printf("Sum = %d", sum);

    return 0;
}