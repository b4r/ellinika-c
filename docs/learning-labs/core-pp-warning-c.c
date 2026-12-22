#include <stdio.h>

int main(void) {
#define WIDTH 8
#if WIDTH < 1
#error WIDTH must be positive
#elif WIDTH < 8
#warning small WIDTH
#endif
    printf("%d\n", WIDTH);
    return 0;
}
