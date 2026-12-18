#include <stdio.h>
#include <stdlib.h>
int main(void) {
    void *p = malloc(sizeof(double));
    if (!p) return 1;
    free_sized(p, sizeof(double));
    puts("ok");
    return 0;
}
