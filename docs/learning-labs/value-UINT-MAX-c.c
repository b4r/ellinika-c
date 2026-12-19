#include <stdio.h>
#include <limits.h>

int main(void) {
    unsigned int value = UINT_MAX;
    if (value < UINT_MAX) ++value;
    puts(value == UINT_MAX ? "at limit" : "advanced");
    return 0;
}
