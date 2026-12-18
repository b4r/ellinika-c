#include <stdio.h>
int main(void) {
    FILE *f = tmpfile(); if (!f) return 1;
    if (fwrite("ABC", 1, 3, f) != 3) { fclose(f); return 1; }
    rewind(f); char b[4] = {0};
    size_t n = fread(b, 1, 3, f);
    printf("%zu %s\n", n, b);
    return fclose(f) == 0 ? 0 : 1;
}
