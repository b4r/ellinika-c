#include <stdio.h>
#include <wchar.h>
int main(void) {
    wchar_t s[] = L"abc";
    if (!(wcscspn(s, L"c") == 2)) return 1;
    puts("ok");
    return 0;
}
