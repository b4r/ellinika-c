#include <stdio.h>
#include <stdint.h>

int main(void) {
    intptr_t value = INTPTR_MAX;
    if (value < INTPTR_MAX) ++value;
    puts(value == INTPTR_MAX ? "at limit" : "advanced");
    return 0;
}
