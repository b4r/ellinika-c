#include <stdio.h>
#include <stdint.h>
#include <wchar.h>

int main(void) {
    wint_t value = WINT_MAX;
    if (value < WINT_MAX) ++value;
    puts(value == WINT_MAX ? "at limit" : "advanced");
    return 0;
}
