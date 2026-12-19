#include <stdio.h>
#include <float.h>

int main(void) {
    int digits = FLT_MANT_DIG;
    printf("%d\n", digits > 0);
    return 0;
}
