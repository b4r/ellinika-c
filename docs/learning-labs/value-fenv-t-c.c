#include <stdio.h>
#include <fenv.h>

int main(void) {
    fenv_t saved;
    int result = fegetenv(&saved);
    printf("%d\n", result == 0);
    return 0;
}
