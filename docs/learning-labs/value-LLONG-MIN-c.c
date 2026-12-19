#include <stdio.h>
#include <limits.h>

int main(void) {
    long long value = LLONG_MIN + 1;
    if (value > LLONG_MIN) --value;
    puts(value == LLONG_MIN ? "at limit" : "above");
    return 0;
}
