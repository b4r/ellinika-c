#include <stdio.h>
#include <wchar.h>
#include <limits.h>
int main(void) {
    mbstate_t st = {0};
    char b[MB_LEN_MAX];
    if (!(wcrtomb(b, 'A', &st) == 1 && b[0] == 'A')) return 1;
    puts("ok");
    return 0;
}
