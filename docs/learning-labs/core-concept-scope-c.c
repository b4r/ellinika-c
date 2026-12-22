#include <stdio.h>

int main(void) {
    int n = 42;
    {
        int n = 7;
        printf("%d ", n);
    }
    printf("%d\n", n);
    return 0;
}
