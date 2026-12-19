#include <stdio.h>
#include <stdarg.h>

static int sum(int count, ...) {
    va_list args;
    va_start(args, count);
    int total = 0;
    for (int i = 0; i < count; ++i) total += va_arg(args, int);
    va_end(args);
    return total;
}

int main(void) {
    int total = sum(3, 2, 4, 6);
    printf("%d\n", total);
    return 0;
}
