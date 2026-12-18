#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <wchar.h>
int main(void) {
    char b[MB_LEN_MAX];
    if (!(wctomb(b, 'A') == 1 && b[0] == 'A')) return 1;
    puts("ok");
    return 0;
}
