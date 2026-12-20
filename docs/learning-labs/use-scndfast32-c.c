#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_fast32_t value;
    if (sscanf("-42", "%" SCNdFAST32, &value) != 1)
        return 1;
    printf("%" PRIdFAST32 "\n", value);
    return 0;
}
