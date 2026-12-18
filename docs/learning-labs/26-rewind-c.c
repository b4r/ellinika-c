#include <stdio.h>
int main(void) {
    FILE *f = tmpfile(); if (!f) return 1;
    if (fputs("Q", f) == EOF) { fclose(f); return 1; }
    rewind(f); printf("%c\n", fgetc(f));
    return fclose(f) == 0 ? 0 : 1;
}
