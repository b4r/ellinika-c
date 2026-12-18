#include <stdio.h>
#include <wchar.h>
int main(void) {
    wchar_t b[6] = L"a";
    wcscat(b, L"bc");
    if (!(wcscmp(b, L"abc") == 0)) return 1;
    puts("ok");
    return 0;
}
