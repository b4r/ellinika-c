#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_fast64_t value = INT_FAST64_MIN + 1;
    if (value > INT_FAST64_MIN) --value;
    puts(value == INT_FAST64_MIN ? "at limit" : "above");
    return 0;
}
