#include <stdio.h>
#include <stdint.h>

int main(void) {
    int64_t value = INT64_MAX;
    if (value < INT64_MAX) ++value;
    puts(value == INT64_MAX ? "at limit" : "advanced");
    return 0;
}
