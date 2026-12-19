#include <stdio.h>

int main(void) {
    struct Point { int x, y; };
    struct Point item = {3, 5};
    printf("%d\n", item.x + item.y);
    return 0;
}
