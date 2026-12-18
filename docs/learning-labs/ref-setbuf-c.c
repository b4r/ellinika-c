#include <stdio.h>
int main(void) {
    FILE *f = tmpfile();
    if (!f) return 1;
    setbuf(f, NULL);
    fclose(f);
    puts("ok");
    return 0;
}
