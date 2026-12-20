#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_least32_t value;
    if (sscanf("-42", "%" SCNdLEAST32, &value) != 1)
        return 1;
    printf("%" PRIdLEAST32 "\n", value);
    return 0;
}
