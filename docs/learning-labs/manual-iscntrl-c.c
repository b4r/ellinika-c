#include <ctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!iscntrl('\n'), !!iscntrl('A'));
    return 0;
}
