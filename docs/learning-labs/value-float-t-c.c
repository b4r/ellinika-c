#include <stdio.h>
#include <math.h>

int main(void) {
    float_t price = 2.50f;
    float_t total = price * 3;
    printf("%.2f\n", (double)total);
    return 0;
}
