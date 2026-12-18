#include <stdio.h>
#include <wctype.h>
int main(void) {
    if (!(towlower(L'A') == L'a')) return 1;
    puts("ok");
    return 0;
}
