#include <complex.h>
#include <stdio.h>
int main(void) {
    long double complex result = cpowl((long double complex)(2.0),(long double complex)(3.0));
    printf("%.1f %.1f\n", (double)creall(result) + 0.0, (double)cimagl(result) + 0.0);
    return 0;
}
