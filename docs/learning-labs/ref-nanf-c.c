#include <stdio.h>
#include <math.h>
int main(void) {
    if (!isnan(nanf(""))) return 1;
    puts("ok");
    return 0;
}
