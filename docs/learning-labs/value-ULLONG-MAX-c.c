#include <stdio.h>
#include <limits.h>

int main(void) {
    unsigned long long value = ULLONG_MAX;
    if (value < ULLONG_MAX) ++value;
    puts(value == ULLONG_MAX ? "at limit" : "advanced");
    return 0;
}
