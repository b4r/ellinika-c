#include <stdio.h>
#include <math.h>
int main(void) {
    int q;
    float r = remquof(7.0f, 4.0f, &q);
    if (r != -1 || q != 2) return 1;
    puts("ok");
    return 0;
}
