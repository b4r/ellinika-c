#include <stdio.h>
#include <math.h>
int main(void) {
    if (!(ffma(4.0, 2.0, 1.0) == 9)) return 1;
    puts("ok");
    return 0;
}
