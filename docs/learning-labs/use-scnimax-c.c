#include <stdio.h>
#include <inttypes.h>

int main(void) {
    intmax_t value;
    if (sscanf("0x2a", "%" SCNiMAX, &value) != 1)
        return 1;
    printf("%" PRIdMAX "\n", value);
    return 0;
}
