#include <stdio.h>
#include <wctype.h>

int main(void) {
    wctype_t digit = wctype("digit");
    if (!digit) return 1;
    printf("%d\n", iswctype(L'7', digit) != 0);
    return 0;
}
