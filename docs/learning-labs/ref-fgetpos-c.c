#include <stdio.h>
int main(void) {
    FILE *f = tmpfile();
    if (!f) return 1;
    fpos_t pos;
    if (fgetpos(f, &pos) || fputs("A", f) == EOF) return 1;
    if (fsetpos(f, &pos)) return 1;
    int ch = fgetc(f);
    fclose(f);
    if (ch != 'A') return 1;
    puts("ok");
    return 0;
}
