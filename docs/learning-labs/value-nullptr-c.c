#include <stdio.h>
#include <stddef.h>

int main(void) {
    int *value = nullptr;
    printf("%d\n", value == nullptr);
    return 0;
}
