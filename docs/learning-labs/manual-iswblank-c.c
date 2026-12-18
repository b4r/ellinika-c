#include <wctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!iswblank(L' '), !!iswblank(L'\n'));
    return 0;
}
