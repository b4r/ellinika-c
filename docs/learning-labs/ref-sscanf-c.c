#include <stdio.h>
#include <stdarg.h>
#include <string.h>
int main(void) {
    int v = 0;
    int n = sscanf("42", "%d", &v);
    if (n != 1 || v != 42) return 1;
    puts("ok");
    return 0;
}
