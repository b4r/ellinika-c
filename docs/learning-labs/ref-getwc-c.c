#include <stdio.h>
#include <wchar.h>
int main(void) {
    wint_t v = getwc(stdin);
    if (v != 'A') return 1;
    puts("ok");
    return 0;
}
