#include <stdio.h>
#include <stdint.h>
#include <wchar.h>

int main(void) {
    wint_t value = WINT_MIN + 1;
    if (value > WINT_MIN) --value;
    puts(value == WINT_MIN ? "at limit" : "above");
    return 0;
}
