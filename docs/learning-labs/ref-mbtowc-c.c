#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
int main(void) {
    wchar_t u;
    if (!(mbtowc(&u, "A", 1) == 1 && u == 'A')) return 1;
    puts("ok");
    return 0;
}
