#include <stdio.h>
#include <wchar.h>
int main(void) {
    if (!(wcscoll(L"a", L"b") < 0)) return 1;
    puts("ok");
    return 0;
}
