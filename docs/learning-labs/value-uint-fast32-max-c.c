#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint_fast32_t value = UINT_FAST32_MAX;
    if (value < UINT_FAST32_MAX) ++value;
    puts(value == UINT_FAST32_MAX ? "at limit" : "advanced");
    return 0;
}
