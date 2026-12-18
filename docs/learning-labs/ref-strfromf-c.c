#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void) {
    char buf[8];
    if (!(strfromf(buf, sizeof buf, "%.1f", 2.5) == 3 && strcmp(buf, "2.5") == 0)) return 1;
    puts("ok");
    return 0;
}
