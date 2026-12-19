#include <stdio.h>
#include <stdint.h>
#include <wchar.h>

int main(void) {
    wchar_t value = WCHAR_MIN + 1;
    if (value > WCHAR_MIN) --value;
    puts(value == WCHAR_MIN ? "at limit" : "above");
    return 0;
}
