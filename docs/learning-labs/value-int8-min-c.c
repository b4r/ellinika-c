#include <stdio.h>
#include <stdint.h>

int main(void) {
    int8_t value = INT8_MIN + 1;
    if (value > INT8_MIN) --value;
    puts(value == INT8_MIN ? "at limit" : "above");
    return 0;
}
