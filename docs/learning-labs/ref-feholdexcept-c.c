#include <stdio.h>
#include <fenv.h>
int main(void) {
    fenv_t saved;
    if (!(feholdexcept(&saved) == 0 && fesetenv(&saved) == 0)) return 1;
    puts("ok");
    return 0;
}
