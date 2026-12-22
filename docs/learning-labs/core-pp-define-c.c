#include <stdio.h>

int main(void) {
#define TWICE(x) (2 * (x))
    printf("%d\n", TWICE(20 + 1));
#undef TWICE
    return 0;
}
