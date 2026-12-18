#include <stdio.h>
#include <wchar.h>
int main(void) {
    if (fputws(L"ok\n", stdout) < 0) return 1;
    return 0;
}
