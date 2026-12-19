#include <stdio.h>
#include <time.h>

int main(void) {
    clock_t step = CLOCKS_PER_SEC;
    printf("%.1f\n", (double)step / CLOCKS_PER_SEC);
    return 0;
}
