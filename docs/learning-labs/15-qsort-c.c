#include <stdio.h>
#include <stdlib.h>
static int cmp(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}
int main(void) {
    int a[] = {3, 1, 2};
    qsort(a, 3, sizeof a[0], cmp);
    printf("%d %d %d\n", a[0], a[1], a[2]);
}
