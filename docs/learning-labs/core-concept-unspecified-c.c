#include <stdio.h>
static int mark(int n) { printf("%d", n); return n; }

int main(void) {
    printf(" = %d\n", mark(2) + mark(3));
    return 0;
}
