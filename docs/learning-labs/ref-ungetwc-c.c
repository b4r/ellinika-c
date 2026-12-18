#include <stdio.h>
#include <wchar.h>
int main(void) {
    if (!(fgetwc(stdin) == L'A' && ungetwc(L'B', stdin) == L'B' && fgetwc(stdin) == L'B')) return 1;
    puts("ok");
    return 0;
}
