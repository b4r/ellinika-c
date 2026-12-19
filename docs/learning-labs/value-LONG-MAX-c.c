#include <stdio.h>
#include <limits.h>

int main(void) {
    long value = LONG_MAX;
    if (value < LONG_MAX) ++value;
    puts(value == LONG_MAX ? "at limit" : "advanced");
    return 0;
}
