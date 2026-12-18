#include <complex.h>
#include <stdio.h>
int main(void) {
    float result = cargf((float complex)(1.0));
    printf("%.1f\n", (double)result + 0.0);
    return 0;
}
