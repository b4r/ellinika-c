#include <stdio.h>
#include <time.h>

int main(void) {
    clock_t value = CLOCKS_PER_SEC;
    printf("%.1f\n", (double)value / CLOCKS_PER_SEC);
    return 0;
}
