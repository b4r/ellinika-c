#include <stdio.h>
#include <limits.h>

int main(void) {
    unsigned char value = UCHAR_MAX;
    if (value < UCHAR_MAX) ++value;
    puts(value == UCHAR_MAX ? "at limit" : "advanced");
    return 0;
}
