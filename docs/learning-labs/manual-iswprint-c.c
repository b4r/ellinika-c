#include <wctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!iswprint(L' '), !!iswprint(L'\n'));
    return 0;
}
