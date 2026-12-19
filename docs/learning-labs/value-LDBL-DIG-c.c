#include <stdio.h>
#include <float.h>

int main(void) {
    int digits = LDBL_DIG;
    printf("%d\n", digits >= 6);
    return 0;
}
