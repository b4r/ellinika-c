#include <stdio.h>

int main(void) {
    constexpr int width = 4;
    int data[width] = {1, 2, 3, 4};
    printf("%d\n", data[width - 1]);
    return 0;
}
