#include <stdio.h>

int main(void) {
    int number = 42;
    void *data = &number;
    int *item = data;
    printf("%d\n", *item);
    return 0;
}
