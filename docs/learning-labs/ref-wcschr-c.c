#include <stdio.h>
#include <wchar.h>
int main(void) {
    wchar_t s[] = L"aba";
    if (!(wcschr(s, L'a') == s)) return 1;
    puts("ok");
    return 0;
}
