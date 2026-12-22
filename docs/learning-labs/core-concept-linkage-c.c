#include <stdio.h>
static int count = 42;
static int read_count(void) { return count; }

int main(void) {
    printf("%d\n", read_count());
    return 0;
}
