#include <stdio.h>
int main(void) {
    FILE *f = tmpfile(); if (!f) return 1;
    if (fwrite("abc", 1, 3, f) != 3) { fclose(f); return 1; }
    long pos = ftell(f); if (pos < 0) { fclose(f); return 1; }
    printf("%ld\n", pos);
    return fclose(f) == 0 ? 0 : 1;
}
