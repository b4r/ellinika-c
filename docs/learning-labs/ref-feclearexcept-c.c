#include <stdio.h>
#include <fenv.h>
int main(void) {
    if (feclearexcept(FE_ALL_EXCEPT)) return 1;
    if (!(feclearexcept(FE_ALL_EXCEPT) == 0 && fetestexcept(FE_ALL_EXCEPT) == 0)) return 1;
    puts("ok");
    return 0;
}
