#include <stdio.h>
#include <wchar.h>
int main(void) {
    wchar_t s[] = L"aba";
    if (!(wcsrchr(s, L'a') == s + 2)) return 1;
    puts("ok");
    return 0;
}
