#include <stdio.h>
#include <limits.h>

int main(void) {
    int value = INT_MIN + 1;
    if (value > INT_MIN) --value;
    puts(value == INT_MIN ? "at limit" : "above");
    return 0;
}
