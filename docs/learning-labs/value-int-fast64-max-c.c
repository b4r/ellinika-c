#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_fast64_t value = INT_FAST64_MAX;
    if (value < INT_FAST64_MAX) ++value;
    puts(value == INT_FAST64_MAX ? "at limit" : "advanced");
    return 0;
}
