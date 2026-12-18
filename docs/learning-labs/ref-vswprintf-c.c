#include <stdio.h>
#include <wchar.h>
#include <stdarg.h>
#include <string.h>
static int demo(const wchar_t *format, ...) {
    va_list ap;
    va_start(ap, format);
    wchar_t b[8];
    int n = vswprintf(b, 8, format, ap);
    va_end(ap);
    if (n != 2 || wcscmp(b, L"42")) return -1;
    return n;
}
int main(void) {
    int n = demo(L"%d", 42);
    if (n != 2) return 1;
    puts("ok");
    return 0;
}
