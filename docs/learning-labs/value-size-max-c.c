#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

int main(void) {
    size_t value = SIZE_MAX;
    if (value < SIZE_MAX) ++value;
    puts(value == SIZE_MAX ? "at limit" : "advanced");
    return 0;
}
