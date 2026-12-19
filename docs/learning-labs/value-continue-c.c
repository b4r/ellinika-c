#include <stdio.h>

int main(void) {
    int total = 0;
    for (int i = 1; i <= 4; ++i) {
        if (i % 2) continue;
        total += i;
    }
    printf("%d\n", total);
    return 0;
}
