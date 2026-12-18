#include <stdio.h>
int main(void) {
    FILE *f = tmpfile(); if (!f) return 1;
    (void)fgetc(f);
    int before = feof(f) != 0;
    clearerr(f);
    printf("%d %d\n", before, feof(f) != 0);
    return fclose(f) == 0 ? 0 : 1;
}
