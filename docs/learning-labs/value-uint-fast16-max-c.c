#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint_fast16_t value = UINT_FAST16_MAX;
    if (value < UINT_FAST16_MAX) ++value;
    puts(value == UINT_FAST16_MAX ? "at limit" : "advanced");
    return 0;
}
