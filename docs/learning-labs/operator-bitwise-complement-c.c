#include <stdio.h>

int main(void) {
    unsigned int x = 6u;
    printf("%u\n", (~ x) & 7u);
    return 0;
}
