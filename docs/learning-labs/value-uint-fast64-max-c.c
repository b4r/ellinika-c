#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint_fast64_t value = UINT_FAST64_MAX;
    if (value < UINT_FAST64_MAX) ++value;
    puts(value == UINT_FAST64_MAX ? "at limit" : "advanced");
    return 0;
}
