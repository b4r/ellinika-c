#include <stdio.h>
#include <wchar.h>
int main(void) {
    wint_t v = fputwc('A', stdout);
    if (v != 'A') return 1;
    return 0;
}
