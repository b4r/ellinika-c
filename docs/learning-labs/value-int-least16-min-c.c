#include <stdio.h>
#include <stdint.h>

int main(void) {
    int_least16_t value = INT_LEAST16_MIN + 1;
    if (value > INT_LEAST16_MIN) --value;
    puts(value == INT_LEAST16_MIN ? "at limit" : "above");
    return 0;
}
