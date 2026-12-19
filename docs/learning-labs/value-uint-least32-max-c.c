#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint_least32_t value = UINT_LEAST32_MAX;
    if (value < UINT_LEAST32_MAX) ++value;
    puts(value == UINT_LEAST32_MAX ? "at limit" : "advanced");
    return 0;
}
