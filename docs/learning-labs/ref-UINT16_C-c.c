#include <stdio.h>
#include <stdint.h>
int main(void) {
    uint_least16_t k = UINT16_C(42);
    if (k != 42) return 1;
    puts("ok");
    return 0;
}
