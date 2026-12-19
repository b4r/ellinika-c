#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_least16_t value = INT_LEAST16_MAX;
    if (value < INT_LEAST16_MAX) ++value;
    puts(value == INT_LEAST16_MAX ? "at limit" : "advanced");
    return 0;
}
