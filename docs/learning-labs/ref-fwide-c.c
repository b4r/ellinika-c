#include <stdio.h>
#include <wchar.h>
int main(void) {
    FILE *f = tmpfile();
    if (!f) return 1;
    int wide = fwide(f, 1);
    fclose(f);
    if (!(wide > 0)) return 1;
    puts("ok");
    return 0;
}
