#include <stdio.h>

int main(void) {
    register int count = 3;
    count += 4;
    printf("%d\n", count);
    return 0;
}
