#include <stdio.h>

int main(void) {
    int data[4];
    printf("%zu\n", sizeof data / sizeof data[0]);
    return 0;
}
