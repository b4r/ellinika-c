#include <stdio.h>
#include <wchar.h>
int main(void) {
    if (!(wcsncmp(L"abc", L"abd", 2) == 0)) return 1;
    puts("ok");
    return 0;
}
