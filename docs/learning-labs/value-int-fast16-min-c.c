#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_fast16_t value = INT_FAST16_MIN + 1;
    if (value > INT_FAST16_MIN) --value;
    puts(value == INT_FAST16_MIN ? "at limit" : "above");
    return 0;
}
