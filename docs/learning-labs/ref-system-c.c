#include <stdio.h>
#include <stdlib.h>
int main(void) {
    int available = system(NULL);
    puts(available ? "available" : "absent");
    return 0;
}
