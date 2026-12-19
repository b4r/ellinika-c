#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_least32_t value = INT_LEAST32_MIN + 1;
    if (value > INT_LEAST32_MIN) --value;
    puts(value == INT_LEAST32_MIN ? "at limit" : "above");
    return 0;
}
