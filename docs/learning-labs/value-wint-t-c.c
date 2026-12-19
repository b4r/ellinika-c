#include <stdio.h>
#include <wchar.h>

int main(void) {
    wint_t value = btowc('A');
    if (value == WEOF) return 1;
    printf("%c\n", wctob(value));
    return 0;
}
