#include <stdio.h>
#include <stdint.h>

int main(void) {
    int32_t value = INT32_MIN + 1;
    if (value > INT32_MIN) --value;
    puts(value == INT32_MIN ? "at limit" : "above");
    return 0;
}
