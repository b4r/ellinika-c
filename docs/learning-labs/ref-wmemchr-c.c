#include <stdio.h>
#include <wchar.h>
int main(void) {
    wchar_t s[] = L"abc";
    if (!(wmemchr(s, 'b', 3) == s + 1)) return 1;
    puts("ok");
    return 0;
}
