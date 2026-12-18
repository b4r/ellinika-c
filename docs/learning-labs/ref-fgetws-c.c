#include <stdio.h>
#include <wchar.h>
int main(void) {
    wchar_t b[4];
    if (!(fgetws(b, 4, stdin) && b[1] == L'\n')) return 1;
    puts("ok");
    return 0;
}
