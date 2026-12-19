#include <stdio.h>
#include <stdint.h>

int main(void) {
    int16_t value = INT16_MAX;
    if (value < INT16_MAX) ++value;
    puts(value == INT16_MAX ? "at limit" : "advanced");
    return 0;
}
