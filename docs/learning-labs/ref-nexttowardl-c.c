#include <stdio.h>
#include <math.h>
int main(void) {
    if (!(nexttowardl(1.0L, 2.0L) > 1)) return 1;
    puts("ok");
    return 0;
}
