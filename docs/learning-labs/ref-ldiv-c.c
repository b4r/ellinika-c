#include <stdio.h>
#include <stdlib.h>
int main(void) {
    ldiv_t r = ldiv(-7, 3);
    if (!(r.quot == -2 && r.rem == -1)) return 1;
    puts("ok");
    return 0;
}
