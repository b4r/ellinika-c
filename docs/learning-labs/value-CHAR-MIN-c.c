#include <stdio.h>
#include <limits.h>

int main(void) {
    char value = CHAR_MIN + 1;
    if (value > CHAR_MIN) --value;
    puts(value == CHAR_MIN ? "at limit" : "above");
    return 0;
}
