#include <stdio.h>
#include <wchar.h>
int main(void) {
    wint_t v = putwchar('A');
    if (v != 'A') return 1;
    return 0;
}
