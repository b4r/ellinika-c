#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uintmax_t value;
    if (sscanf("42", "%" SCNuMAX, &value) != 1)
        return 1;
    printf("%" PRIuMAX "\n", value);
    return 0;
}
