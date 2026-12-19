#include <stdio.h>

int main(void) {
    unsigned int x = 6u;
    x |= 3u;
    printf("%u\n", x);
    return 0;
}
