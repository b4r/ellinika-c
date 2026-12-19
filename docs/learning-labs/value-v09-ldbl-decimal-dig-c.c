#include <stdio.h>
#include <float.h>

int main(void) {
    int digits = LDBL_DECIMAL_DIG;
    printf("%.*Lg\n", digits, (long double)1.25);
    return 0;
}
