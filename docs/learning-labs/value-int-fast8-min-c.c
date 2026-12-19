#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_fast8_t value = INT_FAST8_MIN + 1;
    if (value > INT_FAST8_MIN) --value;
    puts(value == INT_FAST8_MIN ? "at limit" : "above");
    return 0;
}
