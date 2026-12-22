#include <stdio.h>

int main(void) {
    int n = 40;
    int before = n++;
    ++n;
    printf("%d %d\n", before, n);
    return 0;
}
