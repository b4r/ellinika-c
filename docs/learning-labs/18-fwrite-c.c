#include <stdio.h>
int main(void) {
    FILE *f = tmpfile(); if (!f) return 1;
    const char s[] = "XY";
    size_t n = fwrite(s, 1, 2, f);
    if (n != 2 || fflush(f) != 0) { fclose(f); return 1; }
    rewind(f); char out[3] = {0};
    if (fread(out, 1, 2, f) != 2) { fclose(f); return 1; }
    printf("%zu %s\n", n, out);
    return fclose(f) == 0 ? 0 : 1;
}
