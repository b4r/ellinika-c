#include <stdio.h>

int main(void) {
#if defined(__STDC_NO_ATOMICS__) || defined(__STDC_NO_THREADS__)
    puts("limited");
#else
    puts("check headers");
#endif
    return 0;
}
