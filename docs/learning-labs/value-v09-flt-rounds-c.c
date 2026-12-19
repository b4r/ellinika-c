#include <stdio.h>
#include <float.h>

int main(void) {
    int mode = FLT_ROUNDS;
    printf("%d\n", mode == 1);
    return 0;
}
