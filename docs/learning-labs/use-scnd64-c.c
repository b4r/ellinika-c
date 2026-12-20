#include <stdio.h>
#include <inttypes.h>

int main(void) {
    int64_t value;
    if (sscanf("-42", "%" SCNd64, &value) != 1)
        return 1;
    printf("%" PRId64 "\n", value);
    return 0;
}
