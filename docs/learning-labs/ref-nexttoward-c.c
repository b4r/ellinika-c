#include <stdio.h>
#include <math.h>
int main(void) {
    if (!(nexttoward(1.0, 2.0L) > 1)) return 1;
    puts("ok");
    return 0;
}
