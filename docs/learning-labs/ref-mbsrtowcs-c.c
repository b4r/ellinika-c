#include <stdio.h>
#include <wchar.h>
int main(void) {
    mbstate_t st = {0};
    const char *p = "A";
    wchar_t b[2];
    if (!(mbsrtowcs(b, &p, 2, &st) == 1 && b[1] == 0)) return 1;
    puts("ok");
    return 0;
}
