#include <stdio.h>

int main(void) {
    int number = 5;
    int *item = &number;
    *item += 2;
    printf("%d\n", number);
    return 0;
}
