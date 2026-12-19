#include <stdio.h>
#include <stdint.h>

int main(void) {
    intmax_t value = INTMAX_MIN + 1;
    if (value > INTMAX_MIN) --value;
    puts(value == INTMAX_MIN ? "at limit" : "above");
    return 0;
}
