#include <stdio.h>
#include <wctype.h>
int main(void) {
    wctrans_t d = wctrans("toupper");
    if (!d || !(towctrans(L'a', d) == L'A')) return 1;
    puts("ok");
    return 0;
}
