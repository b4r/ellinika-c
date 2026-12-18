#include <stdio.h>
#include <wchar.h>
int main(void) {
    if (!(wmemcmp(L"12", L"13", 2) < 0)) return 1;
    puts("ok");
    return 0;
}
