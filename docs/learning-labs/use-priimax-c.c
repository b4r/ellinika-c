#include <stdio.h>
#include <inttypes.h>

int main(void) {
    intmax_t value = -42;
    printf("%" PRIiMAX "\n", value);
    return 0;
}
