#include <stdio.h>
#include <math.h>
int main(void) {
    int q;
    long double r = remquol(7.0L, 4.0L, &q);
    if (r != -1 || q != 2) return 1;
    puts("ok");
    return 0;
}
