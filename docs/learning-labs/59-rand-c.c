#include <stdio.h>
#include <stdlib.h>
int main(void) {
    int n = rand();
    printf("%d\n", n >= 0 && n <= RAND_MAX);
}
