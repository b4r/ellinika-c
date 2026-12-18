#include <stdio.h>
#include <stdlib.h>
int main(void) {
    size_t n = 5;
    size_t limit = 4;
    int *p = n <= limit ? malloc(n * sizeof *p) : NULL;
    if (!p) {
        puts("no storage");
        return 0;
    }
    free(p);
    return 0;
}
