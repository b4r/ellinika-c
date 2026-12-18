#include <stdio.h>
int main(void) {
    FILE *f = tmpfile();
    if (!f) return 1;
    puts(fclose(f) == 0 ? "closed" : "error");
}
