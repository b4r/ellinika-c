#include <stdio.h>
#include <stdlib.h>
int main(void) {
    lldiv_t r = lldiv(-7, 3);
    if (!(r.quot == -2 && r.rem == -1)) return 1;
    puts("ok");
    return 0;
}
