#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
int main(void) {
    const wchar_t *p = L"A";
    char b[2];
    if (!(wcstombs(b, p, 2) == 1 && b[1] == 0)) return 1;
    puts("ok");
    return 0;
}
