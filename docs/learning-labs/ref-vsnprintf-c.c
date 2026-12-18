#include <stdio.h>
#include <stdarg.h>
#include <string.h>
static int demo(const char *format, ...) {
    va_list ap;
    va_start(ap, format);
    char b[8];
    int n = vsnprintf(b, 8, format, ap);
    va_end(ap);
    if (n != 2 || strcmp(b, "42")) return -1;
    return n;
}
int main(void) {
    int n = demo("%d", 42);
    if (n != 2) return 1;
    puts("ok");
    return 0;
}
