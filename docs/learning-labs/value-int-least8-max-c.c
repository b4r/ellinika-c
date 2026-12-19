#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_least8_t value = INT_LEAST8_MAX;
    if (value < INT_LEAST8_MAX) ++value;
    puts(value == INT_LEAST8_MAX ? "at limit" : "advanced");
    return 0;
}
