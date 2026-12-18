#include <stdio.h>
#include <wchar.h>
int main(void) {
    wchar_t b[6] = L"a";
    wcsncat(b, L"bc", 2);
    if (!(wcscmp(b, L"abc") == 0)) return 1;
    puts("ok");
    return 0;
}
