#include <stdio.h>
#include <wchar.h>
int main(void) {
    wchar_t s[] = L"abc";
    if (!(wcsspn(s, L"ab") == 2)) return 1;
    puts("ok");
    return 0;
}
