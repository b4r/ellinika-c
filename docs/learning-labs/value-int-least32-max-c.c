#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_least32_t value = INT_LEAST32_MAX;
    if (value < INT_LEAST32_MAX) ++value;
    puts(value == INT_LEAST32_MAX ? "at limit" : "advanced");
    return 0;
}
