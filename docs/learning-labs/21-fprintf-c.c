#include <stdio.h>
int main(void) {
    int n = fprintf(stdout, "%s=%d\n", "age", 8);
    if (n < 0) return 1;
    printf("count=%d\n", n);
}
