#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

int main(void) {
    ptrdiff_t value = PTRDIFF_MIN + 1;
    if (value > PTRDIFF_MIN) --value;
    puts(value == PTRDIFF_MIN ? "at limit" : "above");
    return 0;
}
