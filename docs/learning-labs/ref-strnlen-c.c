#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
int main(void) {
    char s[2] = {'a', 'b'};
    if (!(strnlen(s, 2) == 2)) return 1;
    puts("ok");
    return 0;
}
