#include <stdio.h>
#include <stdlib.h>

int main(void) {
    ldiv_t result = ldiv(17, 5);
    printf("%d %d\n", (int)result.quot, (int)result.rem);
    return 0;
}
