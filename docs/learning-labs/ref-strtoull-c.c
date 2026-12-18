#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <wchar.h>
int main(void) {
    const char *s = "42x";
    char *end;
    errno = 0;
    unsigned long long v = strtoull(s, &end, 10);
    if (!(end != s && errno != ERANGE && v == 42 && *end == 'x')) return 1;
    puts("ok");
    return 0;
}
