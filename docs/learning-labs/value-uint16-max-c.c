#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint16_t value = UINT16_MAX;
    if (value < UINT16_MAX) ++value;
    puts(value == UINT16_MAX ? "at limit" : "advanced");
    return 0;
}
