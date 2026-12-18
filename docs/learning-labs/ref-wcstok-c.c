#include <stdio.h>
#include <wchar.h>
int main(void) {
    wchar_t s[] = L"a:b", *p;
    wchar_t *first = wcstok(s, L":", &p);
    wchar_t *second = wcstok(NULL, L":", &p);
    if (!(first && second && *second == L'b')) return 1;
    puts("ok");
    return 0;
}
