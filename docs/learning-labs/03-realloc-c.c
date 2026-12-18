#include <stdio.h>
#include <stdlib.h>
int main(void) {
    int *p = malloc(sizeof *p);
    if (!p) return 1;
    p[0] = 7;
    int *tmp = realloc(p, 2 * sizeof *p);
    if (!tmp) { free(p); return 1; }
    p = tmp; p[1] = 8;
    printf("%d\n", p[0] + p[1]);
    free(p);
}
