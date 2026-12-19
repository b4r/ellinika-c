#include <stdio.h>

int main(void) {
    unsigned _BitInt(9) value = 511;
    ++value;
    printf("%u\n", (unsigned)value);
    return 0;
}
