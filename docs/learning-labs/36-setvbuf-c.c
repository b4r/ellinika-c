#include <stdio.h>
int main(void) {
    FILE *f = tmpfile(); if (!f) return 1;
    if (setvbuf(f, NULL, _IONBF, 0) != 0) { fclose(f); return 1; }
    if (fputs("ok", f) == EOF) { fclose(f); return 1; }
    puts("configured");
    return fclose(f) == 0 ? 0 : 1;
}
