#include <stdio.h>
#include <stdint.h>
int main(void) {
    int_least32_t k = INT32_C(42);
    if (k != 42) return 1;
    puts("ok");
    return 0;
}
