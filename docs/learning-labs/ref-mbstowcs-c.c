#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
int main(void) {
    const char *p = "A";
    wchar_t b[2];
    if (!(mbstowcs(b, p, 2) == 1 && b[1] == 0)) return 1;
    puts("ok");
    return 0;
}
