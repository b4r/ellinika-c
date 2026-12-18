#include <stdio.h>
#include <stdarg.h>
static int first(int count, ...) {
    if (count < 1) return 0;
    va_list ap, copy;
    va_start(ap, count);
    va_copy(copy, ap);
    int n = va_arg(copy, int);
    va_end(copy);
    va_end(ap);
    return n;
}
int main(void) {
    printf("%d\n", first(1, 42));
    return 0;
}
