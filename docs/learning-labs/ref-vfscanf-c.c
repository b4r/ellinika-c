#include <stdio.h>
#include <stdarg.h>
#include <string.h>
static int demo(const char *format, ...) {
    va_list ap;
    va_start(ap, format);
    int n = vfscanf(stdin, format, ap);
    va_end(ap);
    return n;
}
int main(void) {
    int v = 0;
    int n = demo("%d", &v);
    if (n != 1 || v != 42) return 1;
    puts("ok");
    return 0;
}
