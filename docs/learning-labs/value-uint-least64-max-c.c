#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint_least64_t value = UINT_LEAST64_MAX;
    if (value < UINT_LEAST64_MAX) ++value;
    puts(value == UINT_LEAST64_MAX ? "at limit" : "advanced");
    return 0;
}
