#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <wchar.h>
int main(void) {
    const char *s = "42x";
    char *end;
    errno = 0;
    long double v = strtold(s, &end);
    if (!(end != s && errno != ERANGE && v == 42 && *end == 'x')) return 1;
    puts("ok");
    return 0;
}
