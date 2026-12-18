#include <stdio.h>
int main(void) {
    FILE *f = tmpfile(); if (!f) return 1;
    if (fputs("17 pear", f) == EOF) { fclose(f); return 1; }
    rewind(f); int n = 0; char word[8] = {0};
    int rc = fscanf(f, "%d %7s", &n, word);
    if (rc != 2) { fclose(f); return 1; }
    printf("%d %s\n", n, word);
    return fclose(f) == 0 ? 0 : 1;
}
