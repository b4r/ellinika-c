#include <stdio.h>
#include <inttypes.h>
#include <errno.h>
#include <wchar.h>
int main(void) {
    const wchar_t *s = L"42x";
    wchar_t *end;
    errno = 0;
    uintmax_t v = wcstoumax(s, &end, 10);
    if (!(end != s && errno != ERANGE && v == 42 && *end == 'x')) return 1;
    puts("ok");
    return 0;
}
