#include <stdio.h>

static int square(int value) { return value * value; }

int main(void) {
    int result = square(4);
    printf("%d\n", result);
    return 0;
}
