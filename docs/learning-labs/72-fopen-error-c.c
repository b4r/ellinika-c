#include <stdio.h>
int main(void) {
    FILE *f = fopen("missing-directory/example.txt", "rb");
    if (f) { fclose(f); return 1; }
    puts("open failed");
    return 0;
}
