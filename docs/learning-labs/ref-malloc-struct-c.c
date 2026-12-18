#include <stdio.h>
#include <stdlib.h>
int main(void) {
    struct point { int x, y; };
    struct point *p = malloc(50 * sizeof *p);
    if (!p) return 1;
    p[0] = (struct point){3, 4};
    printf("%d,%d\n", p[0].x, p[0].y);
    free(p);
    return 0;
}
