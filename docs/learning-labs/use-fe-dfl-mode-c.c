#include <stdio.h>
#include <fenv.h>

int main(void) {
#ifdef FE_DFL_MODE
    puts(fesetmode(FE_DFL_MODE) == 0 ? "restored" : "failed");
#else
    puts("unavailable");
#endif
    return 0;
}
