#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <wchar.h>
int main(void) {
    wchar_t s[2] = {'a', 'b'};
    if (!(wcsnlen(s, 2) == 2)) return 1;
    puts("ok");
    return 0;
}
