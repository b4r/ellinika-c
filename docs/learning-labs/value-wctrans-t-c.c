#include <stdio.h>
#include <wctype.h>

int main(void) {
    wctrans_t lower = wctrans("tolower");
    if (!lower) return 1;
    printf("%d\n", towctrans(L'A', lower) == L'a');
    return 0;
}
