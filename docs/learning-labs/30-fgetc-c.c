#include <stdio.h>
int main(void) {
    FILE *f = tmpfile(); if (!f) return 1;
    if (fputc(65, f) == EOF) { fclose(f); return 1; }
    rewind(f); int ch = fgetc(f);
    printf("%c\n", ch);
    return fclose(f) == 0 ? 0 : 1;
}
