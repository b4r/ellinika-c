#include <stdio.h>
#include <stdlib.h>
int main(void) {
    srand(123u); int a = rand();
    srand(123u); int b = rand();
    printf("%d\n", a == b);
}
