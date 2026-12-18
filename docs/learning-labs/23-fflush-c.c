#include <stdio.h>
int main(void) {
    FILE *f = tmpfile(); if (!f) return 1;
    if (fputs("OK", f) == EOF || fflush(f) != 0) { fclose(f); return 1; }
    rewind(f); int a = fgetc(f), b = fgetc(f);
    printf("%c%c\n", a, b);
    return fclose(f) == 0 ? 0 : 1;
}
