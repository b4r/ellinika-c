#include <stdio.h>
#include <wchar.h>
int main(void) {
    wchar_t b[6] = L"";
    wmemmove(b, L"bc", 3);
    if (!(wcscmp(b, L"bc") == 0)) return 1;
    puts("ok");
    return 0;
}
