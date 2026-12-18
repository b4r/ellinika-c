#include <stdio.h>
#include <math.h>
int main(void) {
    if (!((!!isgreater(2.0,1.0)) == 1)) return 1;
    puts("ok");
    return 0;
}
