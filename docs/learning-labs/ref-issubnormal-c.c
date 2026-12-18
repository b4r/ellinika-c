#include <stdio.h>
#include <math.h>
int main(void) {
    if (!((!!issubnormal(1.0)) == 0)) return 1;
    puts("ok");
    return 0;
}
