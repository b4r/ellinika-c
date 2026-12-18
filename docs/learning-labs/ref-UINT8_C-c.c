#include <stdio.h>
#include <stdint.h>
int main(void) {
    uint_least8_t k = UINT8_C(42);
    if (k != 42) return 1;
    puts("ok");
    return 0;
}
