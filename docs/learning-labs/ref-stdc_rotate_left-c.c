#include <stdio.h>
#include <stdbit.h>
int main(void) {
    if (!(stdc_rotate_left(2u, 1u) == 4u)) return 1;
    puts("ok");
    return 0;
}
