#include <stdio.h>
#include <stdint.h>

int main(void) {
    int16_t value = INT16_MIN + 1;
    if (value > INT16_MIN) --value;
    puts(value == INT16_MIN ? "at limit" : "above");
    return 0;
}
