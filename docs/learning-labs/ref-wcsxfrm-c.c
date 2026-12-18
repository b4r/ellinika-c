#include <stdio.h>
#include <wchar.h>
int main(void) {
    wchar_t key[8];
    if (!(wcsxfrm(key, L"abc", 8) < 8)) return 1;
    puts("ok");
    return 0;
}
