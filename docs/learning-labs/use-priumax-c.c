#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uintmax_t value = 42;
    printf("%" PRIuMAX "\n", value);
    return 0;
}
