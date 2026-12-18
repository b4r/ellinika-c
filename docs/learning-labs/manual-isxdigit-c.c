#include <ctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!isxdigit('F'), !!isxdigit('G'));
    return 0;
}
