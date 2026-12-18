#include <ctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!isgraph('A'), !!isgraph(' '));
    return 0;
}
