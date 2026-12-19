#include <stdio.h>
#include <stdint.h>

int main(void) {
    int64_t value = INT64_MIN + 1;
    if (value > INT64_MIN) --value;
    puts(value == INT64_MIN ? "at limit" : "above");
    return 0;
}
