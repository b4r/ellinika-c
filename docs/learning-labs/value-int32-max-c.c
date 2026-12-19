#include <stdio.h>
#include <stdint.h>

int main(void) {
    int32_t value = INT32_MAX;
    if (value < INT32_MAX) ++value;
    puts(value == INT32_MAX ? "at limit" : "advanced");
    return 0;
}
