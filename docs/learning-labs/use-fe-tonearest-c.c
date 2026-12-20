#include <stdio.h>
#include <fenv.h>

int main(void) {
#ifdef FE_TONEAREST
    int mode = fegetround();
    if (mode < 0) return 1;
    if (fesetround(FE_TONEAREST) != 0) return 1;
    puts(fegetround() == FE_TONEAREST ? "selected" : "different");
    if (fesetround(mode) != 0) return 1;
#else
    puts("unavailable");
#endif
    return 0;
}
