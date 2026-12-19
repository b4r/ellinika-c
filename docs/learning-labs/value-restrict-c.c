#include <stdio.h>

static void add_to(int *restrict a, const int *restrict b) {
    *a += *b;
}

int main(void) {
    int left = 2, right = 3;
    add_to(&left, &right);
    printf("%d\n", left);
    return 0;
}
