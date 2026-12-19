#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint8_t value = UINT8_MAX;
    if (value < UINT8_MAX) ++value;
    puts(value == UINT8_MAX ? "at limit" : "advanced");
    return 0;
}
