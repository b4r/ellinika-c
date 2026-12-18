#include <stdio.h>
int main(void) {
    FILE *f = tmpfile();
    if (!f) return 1;
    if (fputs("AB", f) == EOF) { fclose(f); return 1; }
    rewind(f);
    char data[5] = {0};
    size_t n = fread(data, 1, 4, f);
    printf("items: %zu, EOF: %d, error: %d\n", n, !!feof(f), !!ferror(f));
    return fclose(f) != 0;
}
