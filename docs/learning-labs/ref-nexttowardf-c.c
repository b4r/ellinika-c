#include <stdio.h>
#include <math.h>
int main(void) {
    if (!(nexttowardf(1.0f, 2.0L) > 1)) return 1;
    puts("ok");
    return 0;
}
