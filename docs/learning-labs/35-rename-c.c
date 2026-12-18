#include <stdio.h>
int main(void) {
    FILE *f = fopen("old-demo.tmp", "wb"); if (!f) return 1;
    if (fclose(f) != 0) return 1;
    if (rename("old-demo.tmp", "new-demo.tmp") != 0) return 1;
    if (remove("new-demo.tmp") != 0) return 1;
    puts("renamed");
}
