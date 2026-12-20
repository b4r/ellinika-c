#include <stdio.h>
#include <fenv.h>

int main(void) {
    int mode = FE_ALL_EXCEPT;
    if (feclearexcept(mode) != 0) return 1;
    puts(fetestexcept(mode) ? "raised" : "clear");
    return 0;
}
