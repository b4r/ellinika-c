#include <stdio.h>
#include <inttypes.h>
#include <errno.h>
#include <wchar.h>
int main(void) {
    const char *s = "42x";
    char *end;
    errno = 0;
    uintmax_t v = strtoumax(s, &end, 10);
    if (!(end != s && errno != ERANGE && v == 42 && *end == 'x')) return 1;
    puts("ok");
    return 0;
}
