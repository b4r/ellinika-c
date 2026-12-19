#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint64_t value = UINT64_MAX;
    if (value < UINT64_MAX) ++value;
    puts(value == UINT64_MAX ? "at limit" : "advanced");
    return 0;
}
