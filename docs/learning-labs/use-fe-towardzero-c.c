#include <stdio.h>
#include <fenv.h>

int main(void) {
#ifdef FE_TOWARDZERO
    int mode = fegetround();
    if (mode < 0) return 1;
    if (fesetround(FE_TOWARDZERO) != 0) return 1;
    puts(fegetround() == FE_TOWARDZERO ? "selected" : "different");
    if (fesetround(mode) != 0) return 1;
#else
    puts("unavailable");
#endif
    return 0;
}
