#include <stdio.h>
#include <math.h>

int main(void) {
#if FP_FAST_FSUBL
    puts("fast");
#else
    puts("no hint");
#endif
    return 0;
}
