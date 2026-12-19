#include <stdio.h>
#include <stdint.h>

int main(void) {
    intmax_t value = INTMAX_MAX;
    if (value < INTMAX_MAX) ++value;
    puts(value == INTMAX_MAX ? "at limit" : "advanced");
    return 0;
}
