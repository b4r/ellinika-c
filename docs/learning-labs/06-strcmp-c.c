#include <stdio.h>
#include <string.h>
int main(void) {
    printf("%d %d\n", strcmp("x", "x") == 0, strcmp("a", "b") < 0);
}
