#include <stdio.h>
#include <wchar.h>
#include <time.h>
int main(void) {
    struct tm d = {.tm_year = 124, .tm_mon = 0, .tm_mday = 1, .tm_isdst = -1};
    wchar_t b[8];
    if (!(wcsftime(b, 8, L"%Y", &d) == 4 && wcscmp(b,L"2024") == 0)) return 1;
    puts("ok");
    return 0;
}
