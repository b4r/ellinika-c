#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint_least8_t value = UINT_LEAST8_MAX;
    if (value < UINT_LEAST8_MAX) ++value;
    puts(value == UINT_LEAST8_MAX ? "at limit" : "advanced");
    return 0;
}
