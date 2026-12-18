#include <stdio.h>
#include <math.h>
int main(void) {
    if (!((!!islessgreater(1.0,2.0)) == 1)) return 1;
    puts("ok");
    return 0;
}
