#include <stdio.h>
#include <stdint.h>
int main(void) {
    uint_least32_t k = UINT32_C(42);
    if (k != 42) return 1;
    puts("ok");
    return 0;
}
