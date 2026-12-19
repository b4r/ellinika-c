#include <stdio.h>
#include <fenv.h>

int main(void) {
    fexcept_t saved;
    int result = fegetexceptflag(&saved, FE_ALL_EXCEPT);
    printf("%d\n", result == 0);
    return 0;
}
