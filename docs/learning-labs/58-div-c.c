#include <stdio.h>
#include <stdlib.h>
int main(void) {
    div_t r = div(17, 5);
    printf("%d %d\n", r.quot, r.rem);
}
