#include <stdio.h>
#include <limits.h>

int main(void) {
    short value = SHRT_MIN + 1;
    if (value > SHRT_MIN) --value;
    puts(value == SHRT_MIN ? "at limit" : "above");
    return 0;
}
