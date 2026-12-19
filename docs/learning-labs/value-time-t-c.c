#include <stdio.h>
#include <time.h>

int main(void) {
    time_t start = 10, end = 15;
    printf("%.0f\n", difftime(end, start));
    return 0;
}
