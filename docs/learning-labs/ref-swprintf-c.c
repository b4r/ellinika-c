#include <stdio.h>
#include <wchar.h>
#include <stdarg.h>
#include <string.h>
int main(void) {
    wchar_t b[8];
    int n = swprintf(b, 8, L"%d", 42);
    if (n != 2) return 1;
    if (wcscmp(b, L"42")) return 1;
    puts("ok");
    return 0;
}
