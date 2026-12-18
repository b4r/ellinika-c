#include <stdio.h>
#include <fenv.h>
int main(void) {
    fexcept_t f;
    if (feclearexcept(FE_ALL_EXCEPT)) return 1;
    if (!(fegetexceptflag(&f, FE_ALL_EXCEPT) == 0 && fetestexceptflag(&f, FE_ALL_EXCEPT) == 0)) return 1;
    puts("ok");
    return 0;
}
