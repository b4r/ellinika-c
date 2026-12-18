#include <wctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!iswalnum(L'A'), !!iswalnum(L'!'));
    return 0;
}
