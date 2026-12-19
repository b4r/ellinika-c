#include <stdio.h>

int main(void) {
    int count = 0;
    for (;;) {
        if (count == 3) break;
        ++count;
    }
    printf("%d\n", count);
    return 0;
}
