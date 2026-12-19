#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_fast16_t value = INT_FAST16_MAX;
    if (value < INT_FAST16_MAX) ++value;
    puts(value == INT_FAST16_MAX ? "at limit" : "advanced");
    return 0;
}
