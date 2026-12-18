#include <stdio.h>
int main(void) {
    FILE *f = tmpfile(); if (!f) return 1;
    if (fwrite("abcd", 1, 4, f) != 4) { fclose(f); return 1; }
    if (fseek(f, 2L, SEEK_SET) != 0) { fclose(f); return 1; }
    printf("%c\n", fgetc(f));
    return fclose(f) == 0 ? 0 : 1;
}
