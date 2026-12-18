#include <stdio.h>
#include <uchar.h>
#include <limits.h>
#include <wchar.h>
int main(void) {
    mbstate_t st = {0};
    char b[MB_LEN_MAX];
    if (!(c16rtomb(b, 'A', &st) == 1 && b[0] == 'A')) return 1;
    puts("ok");
    return 0;
}
