#include <stdio.h>
int main(void) {
    const char *name = "fopen-demo.tmp";
    FILE *f = fopen(name, "wb");
    if (!f) return 1;
    if (fwrite("OK", 1, 2, f) != 2) { fclose(f); return 1; }
    if (fclose(f) != 0) return 1;
    f = fopen(name, "rb");
    if (!f) return 1;
    char s[3] = {0};
    if (fread(s, 1, 2, f) != 2) { fclose(f); return 1; }
    if (fclose(f) != 0 || remove(name) != 0) return 1;
    printf("%s\n", s);
}
