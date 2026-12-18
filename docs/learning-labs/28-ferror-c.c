#include <stdio.h>
int main(void) {
    FILE *f = tmpfile(); if (!f) return 1;
    printf("%d\n", ferror(f) != 0);
    return fclose(f) == 0 ? 0 : 1;
}
