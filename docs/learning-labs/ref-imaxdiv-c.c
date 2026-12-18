#include <stdio.h>
#include <inttypes.h>
int main(void) {
    imaxdiv_t r = imaxdiv(-7, 3);
    if (!(r.quot == -2 && r.rem == -1)) return 1;
    puts("ok");
    return 0;
}
