#include <stdio.h>
#include <inttypes.h>

int main(void) {
    imaxdiv_t result = imaxdiv(17, 5);
    printf("%d %d\n", (int)result.quot, (int)result.rem);
    return 0;
}
