#include <stdio.h>
#include <wchar.h>
int main(void) {
    mbstate_t st = {0};
    const wchar_t *p = L"A";
    char b[2];
    if (!(wcsrtombs(b, &p, 2, &st) == 1 && b[1] == 0)) return 1;
    puts("ok");
    return 0;
}
