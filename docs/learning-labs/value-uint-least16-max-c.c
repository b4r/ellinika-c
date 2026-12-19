#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint_least16_t value = UINT_LEAST16_MAX;
    if (value < UINT_LEAST16_MAX) ++value;
    puts(value == UINT_LEAST16_MAX ? "at limit" : "advanced");
    return 0;
}
