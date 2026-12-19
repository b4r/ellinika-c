#include <stdio.h>
#include <stdint.h>

int main(void) {
    int8_t value = INT8_MAX;
    if (value < INT8_MAX) ++value;
    puts(value == INT8_MAX ? "at limit" : "advanced");
    return 0;
}
