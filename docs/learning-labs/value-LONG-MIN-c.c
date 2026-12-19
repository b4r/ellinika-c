#include <stdio.h>
#include <limits.h>

int main(void) {
    long value = LONG_MIN + 1;
    if (value > LONG_MIN) --value;
    puts(value == LONG_MIN ? "at limit" : "above");
    return 0;
}
