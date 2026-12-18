#include <stdio.h>
#include <stdlib.h>
int main(void) {
    unsigned char *p = calloc(4, sizeof *p);
    if (!p) return 1;
    printf("%u %u\n", (unsigned)p[0], (unsigned)p[3]);
    free(p);
}
