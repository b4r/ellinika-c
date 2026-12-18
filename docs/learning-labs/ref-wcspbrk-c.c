#include <stdio.h>
#include <wchar.h>
int main(void) {
    wchar_t s[] = L"abc";
    if (!(wcspbrk(s, L"bc") == s + 1)) return 1;
    puts("ok");
    return 0;
}
