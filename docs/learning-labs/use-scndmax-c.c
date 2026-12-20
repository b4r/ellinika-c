#include <stdio.h>
#include <inttypes.h>

int main(void) {
    intmax_t value;
    if (sscanf("-42", "%" SCNdMAX, &value) != 1)
        return 1;
    printf("%" PRIdMAX "\n", value);
    return 0;
}
