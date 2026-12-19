#include <stdio.h>
#include <fenv.h>

int main(void) {
    femode_t saved;
    int result = fegetmode(&saved);
    printf("%d\n", result == 0);
    return 0;
}
