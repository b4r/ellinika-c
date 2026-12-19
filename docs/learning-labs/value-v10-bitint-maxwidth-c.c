#include <stdio.h>
#include <limits.h>

int main(void) {
    int width = 17;
    printf("%d\n", width <= BITINT_MAXWIDTH);
    return 0;
}
