#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_fast32_t value = INT_FAST32_MAX;
    if (value < INT_FAST32_MAX) ++value;
    puts(value == INT_FAST32_MAX ? "at limit" : "advanced");
    return 0;
}
