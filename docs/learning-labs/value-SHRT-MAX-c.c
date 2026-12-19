#include <stdio.h>
#include <limits.h>

int main(void) {
    short value = SHRT_MAX;
    if (value < SHRT_MAX) ++value;
    puts(value == SHRT_MAX ? "at limit" : "advanced");
    return 0;
}
