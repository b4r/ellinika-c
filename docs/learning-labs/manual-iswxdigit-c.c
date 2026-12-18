#include <wctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!iswxdigit(L'F'), !!iswxdigit(L'G'));
    return 0;
}
