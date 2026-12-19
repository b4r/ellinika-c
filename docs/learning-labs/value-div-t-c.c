#include <stdio.h>
#include <stdlib.h>

int main(void) {
    div_t result = div(17, 5);
    printf("%d %d\n", (int)result.quot, (int)result.rem);
    return 0;
}
