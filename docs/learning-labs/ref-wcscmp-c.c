#include <stdio.h>
#include <wchar.h>
int main(void) {
    if (!(wcscmp(L"12", L"13") < 0)) return 1;
    puts("ok");
    return 0;
}
