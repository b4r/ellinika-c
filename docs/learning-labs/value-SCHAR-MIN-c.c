#include <stdio.h>
#include <limits.h>

int main(void) {
    signed char value = SCHAR_MIN + 1;
    if (value > SCHAR_MIN) --value;
    puts(value == SCHAR_MIN ? "at limit" : "above");
    return 0;
}
