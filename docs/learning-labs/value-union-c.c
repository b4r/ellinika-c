#include <stdio.h>

int main(void) {
    union Number { int whole; double fraction; };
    union Number item = {.whole = 7};
    printf("%d\n", item.whole);
    return 0;
}
