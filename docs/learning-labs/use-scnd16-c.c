#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int16_t value;
    if (sscanf("-42", "%" SCNd16, &value) != 1)
        return 1;
    printf("%" PRId16 "\n", value);
    return 0;
}
