#include <stdio.h>
#include <stdint.h>

int main(void) {
    intptr_t value = INTPTR_MIN + 1;
    if (value > INTPTR_MIN) --value;
    puts(value == INTPTR_MIN ? "at limit" : "above");
    return 0;
}
