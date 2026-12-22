#include <stdio.h>
#include <stddef.h>

int main(void) {
    int a[] = {42};
    size_t i = 1;
    if (i < sizeof a / sizeof a[0])
        printf("%d\n", a[i]);
    else
        puts("outside");
    return 0;
}
