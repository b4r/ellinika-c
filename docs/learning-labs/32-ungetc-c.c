#include <stdio.h>
int main(void) {
    FILE *f = tmpfile(); if (!f) return 1;
    if (fputs("AB", f) == EOF) { fclose(f); return 1; }
    rewind(f); int a = fgetc(f);
    if (ungetc(a, f) == EOF) { fclose(f); return 1; }
    int first = fgetc(f), second = fgetc(f);
    printf("%c%c\n", first, second);
    return fclose(f) == 0 ? 0 : 1;
}
