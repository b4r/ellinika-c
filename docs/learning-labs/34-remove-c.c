#include <stdio.h>
int main(void) {
    const char *name = "remove-demo.tmp";
    FILE *f = fopen(name, "wb"); if (!f) return 1;
    if (fclose(f) != 0) return 1;
    if (remove(name) != 0) return 1;
    puts("removed");
}
