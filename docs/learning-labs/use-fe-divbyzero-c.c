#include <stdio.h>
#include <fenv.h>

int main(void) {
#ifdef FE_DIVBYZERO
    int mode = FE_DIVBYZERO;
    if (feclearexcept(mode) != 0) return 1;
    puts(fetestexcept(mode) ? "raised" : "clear");
#else
    puts("unavailable");
#endif
    return 0;
}
