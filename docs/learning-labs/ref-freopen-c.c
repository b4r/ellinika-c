#include <stdio.h>
int main(void) {
    FILE *f = tmpfile();
    if (!f) return 1;
    FILE *r = freopen("example.tmp", "wx", f);
    if (!r) return 1;
    int closed = fclose(r);
    if (!(remove("example.tmp") == 0 && closed == 0)) return 1;
    puts("ok");
    return 0;
}
