#include <stdio.h>

static inline int twice(int value) { return value * 2; }

int main(void) {
    int result = twice(6);
    printf("%d\n", result);
    return 0;
}
