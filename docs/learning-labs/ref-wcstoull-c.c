#include <stdio.h>
#include <wchar.h>
#include <errno.h>
int main(void) {
    const wchar_t *s = L"42x";
    wchar_t *end;
    errno = 0;
    unsigned long long v = wcstoull(s, &end, 10);
    if (!(end != s && errno != ERANGE && v == 42 && *end == 'x')) return 1;
    puts("ok");
    return 0;
}
