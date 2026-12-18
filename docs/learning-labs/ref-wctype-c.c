#include <stdio.h>
#include <wctype.h>
int main(void) {
    wctype_t d = wctype("digit");
    if (!d || !(iswctype(L'7', d))) return 1;
    puts("ok");
    return 0;
}
