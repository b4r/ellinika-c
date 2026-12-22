#include <stdio.h>
static int twice(const int *n) { return 2 * *n; }

int main(void) {
    int n = 21;
    printf("%d\n", twice(&n));
    return 0;
}
