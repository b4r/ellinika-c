#include <complex.h>
#include <stdio.h>
int main(void) {
    long double complex result = cacoshl((long double complex)(1.0));
    printf("%.1f %.1f\n", (double)creall(result) + 0.0, (double)cimagl(result) + 0.0);
    return 0;
}
