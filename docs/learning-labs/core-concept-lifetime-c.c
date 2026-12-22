#include <stdio.h>

int main(void) {
    int n = 41;
    {
        int *p = &n;
        ++*p;
    }
    printf("%d\n", n);
    return 0;
}
