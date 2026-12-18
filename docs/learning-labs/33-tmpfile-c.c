#include <stdio.h>
int main(void) {
    FILE *f = tmpfile(); if (!f) return 1;
    if (fputs("temporary", f) == EOF) { fclose(f); return 1; }
    rewind(f); char s[16];
    if (!fgets(s, sizeof s, f)) { fclose(f); return 1; }
    printf("%s\n", s);
    return fclose(f) == 0 ? 0 : 1;
}
