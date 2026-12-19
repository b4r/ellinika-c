#include <stdio.h>
#include <stddef.h>

int main(void) {
    nullptr_t value = nullptr;
    printf("%d\n", value == nullptr);
    return 0;
}
