#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

int main(void) {
    ptrdiff_t value = PTRDIFF_MAX;
    if (value < PTRDIFF_MAX) ++value;
    puts(value == PTRDIFF_MAX ? "at limit" : "advanced");
    return 0;
}
