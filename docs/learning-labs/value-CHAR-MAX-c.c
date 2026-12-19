#include <stdio.h>
#include <limits.h>

int main(void) {
    char value = CHAR_MAX;
    if (value < CHAR_MAX) ++value;
    puts(value == CHAR_MAX ? "at limit" : "advanced");
    return 0;
}
