#include <stdio.h>
#include <math.h>
int main(void) {
    if (!((!!isunordered(NAN,1.0)) == 1)) return 1;
    puts("ok");
    return 0;
}
