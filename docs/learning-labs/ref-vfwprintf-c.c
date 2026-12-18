#include <stdio.h>
#include <wchar.h>
#include <stdarg.h>
#include <string.h>
static int demo(const wchar_t *format, ...) {
    va_list ap;
    va_start(ap, format);
    int n = vfwprintf(stdout, format, ap);
    va_end(ap);
    return n;
}
int main(void) {
    int n = demo(L"%d\n", 42);
    if (n != 3) return 1;
    return 0;
}
