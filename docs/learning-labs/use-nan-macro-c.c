#include <stdio.h>
#include <math.h>

int main(void) {
#ifdef NAN
    puts(isnan(NAN) ? "yes" : "no");
#else
    puts("unavailable");
#endif
    return 0;
}
