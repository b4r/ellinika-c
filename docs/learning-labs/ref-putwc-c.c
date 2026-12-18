#include <stdio.h>
#include <wchar.h>
int main(void) {
    wint_t v = putwc('A', stdout);
    if (v != 'A') return 1;
    return 0;
}
