#include <stdio.h>
#include <limits.h>

int main(void) {
    int value = INT_MAX;
    if (value < INT_MAX) ++value;
    puts(value == INT_MAX ? "at limit" : "advanced");
    return 0;
}
