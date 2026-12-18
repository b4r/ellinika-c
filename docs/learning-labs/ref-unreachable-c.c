#include <stdio.h>
#include <stddef.h>
int main(void) {
    unsigned bit = 7u & 1u;
    if (bit > 1u) unreachable();
    printf("%u\n", bit);
    return 0;
}
