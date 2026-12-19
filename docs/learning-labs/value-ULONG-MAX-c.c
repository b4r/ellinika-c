#include <stdio.h>
#include <limits.h>

int main(void) {
    unsigned long value = ULONG_MAX;
    if (value < ULONG_MAX) ++value;
    puts(value == ULONG_MAX ? "at limit" : "advanced");
    return 0;
}
