#include <stdio.h>
#include <fenv.h>
int main(void) {
    fenv_t saved;
    if (!(fegetenv(&saved) == 0 && feupdateenv(&saved) == 0)) return 1;
    puts("ok");
    return 0;
}
