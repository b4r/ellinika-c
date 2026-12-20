#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int_least16_t value;
    if (sscanf("-42", "%" SCNdLEAST16, &value) != 1)
        return 1;
    printf("%" PRIdLEAST16 "\n", value);
    return 0;
}
