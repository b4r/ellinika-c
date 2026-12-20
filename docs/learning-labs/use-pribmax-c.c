#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uintmax_t value = 42;
    printf("%#" PRIbMAX "\n", value);
    return 0;
}
