#include <stdio.h>
#include <float.h>

int main(void) {
    int support = DBL_IS_IEC_60559;
    printf("%d\n", support != 0);
    return 0;
}
