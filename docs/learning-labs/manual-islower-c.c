#include <ctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!islower('a'), !!islower('A'));
    return 0;
}
