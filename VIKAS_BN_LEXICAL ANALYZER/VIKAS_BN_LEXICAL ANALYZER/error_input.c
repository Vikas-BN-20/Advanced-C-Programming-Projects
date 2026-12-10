#include <stdio.h>

int main()
{
    int abc9 = 5; 
    float f = 1.23f; 
    char c = 'a'; 
    char *s = "hello";
    int x = 5 % 3;
    int arr[3] = {0, 0, 0};
    if (x > 1) {
        x = (1 + 2);
    }
    printf("%d %.2f %c %s %d %d\n", abc9, f, c, s, x, arr[0]);
    return 0;
}
