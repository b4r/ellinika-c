#include <stdio.h>
#include <fenv.h>

int main(void) {
    puts(fesetenv(FE_DFL_ENV) == 0 ? "restored" : "failed");
    return 0;
}
