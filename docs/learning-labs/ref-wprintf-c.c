#include <stdio.h>
#include <wchar.h>
#include <stdarg.h>
#include <string.h>
int main(void) {
    int n = wprintf(L"%d\n", 42);
    if (n != 3) return 1;
    return 0;
}
