#include <stdio.h>
#include <stdint.h>

int main(void) {
    uintptr_t value = UINTPTR_MAX;
    if (value < UINTPTR_MAX) ++value;
    puts(value == UINTPTR_MAX ? "at limit" : "advanced");
    return 0;
}
