#include <stdio.h>
#include <inttypes.h>
int main(void) {
    intmax_t n = 42;
    printf("%" PRIdMAX "\n", n);
    return 0;
}
