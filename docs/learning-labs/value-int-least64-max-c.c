#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_least64_t value = INT_LEAST64_MAX;
    if (value < INT_LEAST64_MAX) ++value;
    puts(value == INT_LEAST64_MAX ? "at limit" : "advanced");
    return 0;
}
