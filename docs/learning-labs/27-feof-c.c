#include <stdio.h>
int main(void) {
    FILE *f = tmpfile(); if (!f) return 1;
    printf("%d ", feof(f) != 0);
    (void)fgetc(f);
    printf("%d\n", feof(f) != 0);
    return fclose(f) == 0 ? 0 : 1;
}
