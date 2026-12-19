#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_least64_t value = INT_LEAST64_MIN + 1;
    if (value > INT_LEAST64_MIN) --value;
    puts(value == INT_LEAST64_MIN ? "at limit" : "above");
    return 0;
}
