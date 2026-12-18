#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
int main(void) {
    if (!(mblen("A", 1) == 1)) return 1;
    puts("ok");
    return 0;
}
