#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_fast32_t value = INT_FAST32_MIN + 1;
    if (value > INT_FAST32_MIN) --value;
    puts(value == INT_FAST32_MIN ? "at limit" : "above");
    return 0;
}
