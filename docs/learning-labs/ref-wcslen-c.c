#include <stdio.h>
#include <wchar.h>
int main(void) {
    if (!(wcslen(L"abc") == 3)) return 1;
    puts("ok");
    return 0;
}
