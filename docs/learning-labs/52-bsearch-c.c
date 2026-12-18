#include <stdio.h>
#include <stdlib.h>
static int cmp(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}
int main(void) {
    int a[] = {2,4,6,8}; int key = 6;
    int *p = bsearch(&key, a, 4, sizeof *a, cmp);
    if (!p) return 1;
    printf("%d\n", *p);
}
