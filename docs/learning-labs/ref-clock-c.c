#include <stdio.h>
#include <time.h>
int main(void) {
    if (!(clock() != (clock_t)-1)) return 1;
    puts("ok");
    return 0;
}
