#include <stdio.h>
#include <float.h>

int main(void) {
    int digits = LDBL_MANT_DIG;
    printf("%d\n", digits > 0);
    return 0;
}
