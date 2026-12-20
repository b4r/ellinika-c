#include <stdio.h>
#include <inttypes.h>

int main(void) {
    uint_least32_t value = 42;
    printf("%" PRIXLEAST32 "\n", value);
    return 0;
}
