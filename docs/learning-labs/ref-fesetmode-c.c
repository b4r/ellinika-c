#include <stdio.h>
#include <fenv.h>
int main(void) {
    femode_t saved;
    if (!(fegetmode(&saved) == 0 && fesetmode(&saved) == 0)) return 1;
    puts("ok");
    return 0;
}
