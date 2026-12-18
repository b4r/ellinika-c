#include <complex.h>
#include <stdio.h>
int main(void) {
    float complex result = catanhf((float complex)(0.0));
    printf("%.1f %.1f\n", (double)crealf(result) + 0.0, (double)cimagf(result) + 0.0);
    return 0;
}
