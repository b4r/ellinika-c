#include <stdio.h>
#include <stdarg.h>
#include <string.h>
int main(void) {
    char b[8];
    int n = sprintf(b, "%d", 42);
    if (n != 2) return 1;
    if (strcmp(b, "42")) return 1;
    puts("ok");
    return 0;
}
