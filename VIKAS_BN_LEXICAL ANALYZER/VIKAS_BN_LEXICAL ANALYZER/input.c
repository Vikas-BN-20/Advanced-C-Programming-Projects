#include <stdio.h>
#define MAX 10

/* simple test program */
int main()
{
    int a = 10, b = 0x1F;
    float pi = 3.14f, e = 2.5e-3;
    char ch = 'A';
    char name[] = "Hello \"World\"";

    // line comment
    if (a >= b && a != 0) {
        a += b;
        a++;
    }
    for (int i = 0; i < MAX; i++)
        printf("%d\n", i);
    return 0;
}
