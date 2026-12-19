#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_fast8_t value = INT_FAST8_MAX;
    if (value < INT_FAST8_MAX) ++value;
    puts(value == INT_FAST8_MAX ? "at limit" : "advanced");
    return 0;
}
