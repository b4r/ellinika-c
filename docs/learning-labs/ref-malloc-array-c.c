#include <stdio.h>
#include <stdlib.h>
int main(void) {
    size_t n = 100;
    int *p = malloc(n * sizeof *p);
    if (!p) return 1;
    for (size_t i = 0; i < n; ++i) p[i] = (int)i;
    printf("%d\n", p[n - 1]);
    free(p);
    return 0;
}
