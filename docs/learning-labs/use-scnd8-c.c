#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int8_t value;
    if (sscanf("-42", "%" SCNd8, &value) != 1)
        return 1;
    printf("%" PRId8 "\n", value);
    return 0;
}
