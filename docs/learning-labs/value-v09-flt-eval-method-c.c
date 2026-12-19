#include <stdio.h>
#include <float.h>

int main(void) {
    int mode = FLT_EVAL_METHOD;
    printf("%d\n", mode == 0);
    return 0;
}
