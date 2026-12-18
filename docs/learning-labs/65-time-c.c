#include <stdio.h>
#include <time.h>
int main(void) {
    time_t t; time_t r = time(&t);
    if (r == (time_t)-1) return 1;
    printf("%d\n", t == r);
}
