#include <stdio.h>
#include <limits.h>

int main(void) {
    signed char value = SCHAR_MAX;
    if (value < SCHAR_MAX) ++value;
    puts(value == SCHAR_MAX ? "at limit" : "advanced");
    return 0;
}
