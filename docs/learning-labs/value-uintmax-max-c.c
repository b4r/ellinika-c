#include <stdio.h>
#include <stdint.h>

int main(void) {
    uintmax_t value = UINTMAX_MAX;
    if (value < UINTMAX_MAX) ++value;
    puts(value == UINTMAX_MAX ? "at limit" : "advanced");
    return 0;
}
