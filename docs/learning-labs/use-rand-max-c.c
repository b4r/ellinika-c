#include <stdio.h>
#include <stdlib.h>

int main(void) {
    puts(rand() <= RAND_MAX ? "yes" : "no");
    return 0;
}
