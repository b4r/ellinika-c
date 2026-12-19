#include <stdio.h>

static int next_count(void) {
    static int count;
    return ++count;
}

int main(void) {
    int first = next_count();
    int last = next_count();
    printf("%d %d\n", first, last);
    return 0;
}
