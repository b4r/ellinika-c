#include <stdio.h>
#include <fenv.h>
int main(void) {
    if (feclearexcept(FE_ALL_EXCEPT)) return 1;
    if (!(feraiseexcept(FE_INEXACT) == 0 && fetestexcept(FE_INEXACT) != 0)) return 1;
    puts("ok");
    return 0;
}
