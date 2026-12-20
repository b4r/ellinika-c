#include <stdio.h>
#include <math.h>

int main(void) {
#if FP_FAST_DSQRTL
    puts("fast");
#else
    puts("no hint");
#endif
    return 0;
}
