#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint_fast8_t value = UINT_FAST8_MAX;
    if (value < UINT_FAST8_MAX) ++value;
    puts(value == UINT_FAST8_MAX ? "at limit" : "advanced");
    return 0;
}
