#include <stdio.h>
int main(void) {
    int values[] = {4, 5, 6};
    size_t count = sizeof values / sizeof values[0];
    printf("count: %zu, middle: %d\n", count, values[1]);
    return 0;
}
