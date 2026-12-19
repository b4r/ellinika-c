#include <stdio.h>
#include <limits.h>

int main(void) {
    long long value = LLONG_MAX;
    if (value < LLONG_MAX) ++value;
    puts(value == LLONG_MAX ? "at limit" : "advanced");
    return 0;
}
