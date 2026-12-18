#include <wctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!iswcntrl(L'\n'), !!iswcntrl(L'A'));
    return 0;
}
