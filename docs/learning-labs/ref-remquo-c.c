#include <stdio.h>
#include <math.h>
int main(void) {
    int q;
    double r = remquo(7.0, 4.0, &q);
    if (r != -1 || q != 2) return 1;
    puts("ok");
    return 0;
}
