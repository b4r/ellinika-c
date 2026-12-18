#include <stdio.h>
#include <time.h>
int main(void) {
    time_t t0 = time(NULL); if (t0 == (time_t)-1) return 1;
    printf("%d\n", difftime(t0,t0) == 0.0);
}
