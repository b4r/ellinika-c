#include <stdio.h>
#include <inttypes.h>
int main(void) {
    if (!(imaxabs(-7) == 7)) return 1;
    puts("ok");
    return 0;
}
