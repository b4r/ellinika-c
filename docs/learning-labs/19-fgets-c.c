#include <stdio.h>
int main(void) {
    FILE *f = tmpfile(); if (!f) return 1;
    if (fputs("blue\n", f) == EOF) { fclose(f); return 1; }
    rewind(f); char line[16];
    if (!fgets(line, sizeof line, f)) { fclose(f); return 1; }
    printf("[%s]", line);
    return fclose(f) == 0 ? 0 : 1;
}
