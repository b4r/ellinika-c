#include <stdio.h>
#include <inttypes.h>

int main(void) {
    intptr_t value;
    if (sscanf("-42", "%" SCNdPTR, &value) != 1)
        return 1;
    printf("%" PRIdPTR "\n", value);
    return 0;
}
