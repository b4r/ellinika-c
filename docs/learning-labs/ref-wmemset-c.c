#include <stdio.h>
#include <wchar.h>
int main(void) {
    wchar_t b[3] = {0};
    wmemset(b, L'x', 2);
    if (!(wcscmp(b, L"xx") == 0)) return 1;
    puts("ok");
    return 0;
}
