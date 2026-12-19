#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_least8_t value = INT_LEAST8_MIN + 1;
    if (value > INT_LEAST8_MIN) --value;
    puts(value == INT_LEAST8_MIN ? "at limit" : "above");
    return 0;
}
