#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint32_t value = UINT32_MAX;
    if (value < UINT32_MAX) ++value;
    puts(value == UINT32_MAX ? "at limit" : "advanced");
    return 0;
}
