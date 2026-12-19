#include <stdio.h>
#include <limits.h>

int main(void) {
    unsigned short value = USHRT_MAX;
    if (value < USHRT_MAX) ++value;
    puts(value == USHRT_MAX ? "at limit" : "advanced");
    return 0;
}
