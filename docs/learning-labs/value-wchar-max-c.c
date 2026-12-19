#include <stdio.h>
#include <stdint.h>
#include <wchar.h>

int main(void) {
    wchar_t value = WCHAR_MAX;
    if (value < WCHAR_MAX) ++value;
    puts(value == WCHAR_MAX ? "at limit" : "advanced");
    return 0;
}
