#include <stdio.h>
#include <float.h>

int main(void) {
    int support = LDBL_HAS_SUBNORM;
    printf("%d\n", support >= -1 && support <= 1);
    return 0;
}
